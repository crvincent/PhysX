cmake_minimum_required(VERSION 3.24)

project(NvFlow LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

find_package(Threads REQUIRED)

option(NVFLOW_BUILD_EDITOR "Build the nvfloweditor sample application" ON)
option(NVFLOW_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(NVFLOW_UPDATE_SUBMODULES "Initialize the Slang and DXC Git submodules during configure" ON)

set(NVFLOW_SLANG_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/slang")
set(NVFLOW_DXC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/dxc")
set(NVFLOW_GLFW_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw")
set(NVFLOW_SUBMODULE_PATHS
    "${NVFLOW_SLANG_SOURCE_DIR}"
    "${NVFLOW_DXC_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/external/vulkan"
)
if(NVFLOW_BUILD_EDITOR)
    list(APPEND NVFLOW_SUBMODULE_PATHS "${NVFLOW_GLFW_SOURCE_DIR}")
endif()
if(APPLE)
    list(APPEND NVFLOW_SUBMODULE_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/external/moltenvk")
endif()

if(NVFLOW_UPDATE_SUBMODULES)
    find_package(Git REQUIRED)
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive --depth 1
            -- ${NVFLOW_SUBMODULE_PATHS}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        RESULT_VARIABLE NVFLOW_SUBMODULE_RESULT
    )
    if(NOT NVFLOW_SUBMODULE_RESULT EQUAL 0)
        message(FATAL_ERROR "Unable to initialize the Slang and DXC submodules")
    endif()
endif()

if(NOT EXISTS "${NVFLOW_SLANG_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "The Slang submodule is not initialized. Run "
        "\"git submodule update --init --recursive\" from the repository root.")
endif()
if(WIN32 AND NOT EXISTS "${NVFLOW_DXC_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "The DXC submodule is not initialized. Run "
        "\"git submodule update --init --recursive\" from the repository root.")
endif()
if(APPLE AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/moltenvk/CMakeLists.txt")
    message(FATAL_ERROR "The MoltenVK submodule is not initialized")
endif()
if(NVFLOW_BUILD_EDITOR AND NOT EXISTS "${NVFLOW_GLFW_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "The GLFW submodule is not initialized")
endif()

if(APPLE)
    set(MVK_EXCLUDE_SPIRV_TOOLS ON CACHE BOOL "" FORCE)
    set(MVK_EXCLUDE_CEREAL ON CACHE BOOL "" FORCE)
    set(MVK_BUILD_SHADER_CONVERTER_TOOL OFF CACHE BOOL "" FORCE)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/external/moltenvk" external/moltenvk EXCLUDE_FROM_ALL)
endif()

if(NVFLOW_BUILD_EDITOR)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    if(UNIX AND NOT APPLE)
        set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
        set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
    endif()
    set(BUILD_SHARED_LIBS ON)
    add_subdirectory("${NVFLOW_GLFW_SOURCE_DIR}" external/glfw EXCLUDE_FROM_ALL)
    set(BUILD_SHARED_LIBS OFF)
endif()

if(APPLE AND NOT TARGET MoltenVK)
    message(FATAL_ERROR "The MoltenVK submodule did not define the expected target")
endif()
if(NVFLOW_BUILD_EDITOR AND NOT TARGET glfw)
    message(FATAL_ERROR "The GLFW submodule did not define the expected target")
endif()

if(APPLE)
    set(SLANG_USE_SYSTEM_VULKAN_HEADERS ON CACHE BOOL "" FORCE)
    set(VulkanHeaders_DIR "${CMAKE_CURRENT_SOURCE_DIR}/cmake" CACHE PATH "" FORCE)
endif()

set(SLANG_ENABLE_CUDA OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_OPTIX OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_NVAPI OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_AFTERMATH OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_DX_ON_VK OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_SLANG_RHI OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_GFX OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_SLANGD OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_SLANGC OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_SLANGI OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_SLANGRT OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_REPLAYER OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_RECORD_REPLAY OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_VALIDATION_VM_BYTECODE OFF CACHE BOOL "" FORCE)
set(SLANG_ENABLE_DXIL ${WIN32} CACHE BOOL "" FORCE)
set(SLANG_ENABLE_PREBUILT_BINARIES OFF CACHE BOOL "" FORCE)
set(SLANG_SLANG_LLVM_FLAVOR "DISABLE" CACHE STRING "" FORCE)
add_subdirectory("${NVFLOW_SLANG_SOURCE_DIR}" external/slang EXCLUDE_FROM_ALL)

if(NOT TARGET slang)
    message(FATAL_ERROR "The Slang submodule did not define the expected slang target")
endif()

set(NVFLOW_SLANG_RUNTIME_TARGETS slang)
if(TARGET slang-glslang)
    list(APPEND NVFLOW_SLANG_RUNTIME_TARGETS slang-glslang)
endif()

if(WIN32)
    set(HLSL_BUILD_DXILCONV OFF CACHE BOOL "" FORCE)
    set(HLSL_OPTIONAL_PROJS_IN_DEFAULT OFF CACHE BOOL "" FORCE)
    set(HLSL_INCLUDE_TESTS OFF CACHE BOOL "" FORCE)
    set(LLVM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(LLVM_INCLUDE_TESTS OFF CACHE BOOL "" FORCE)
    set(LLVM_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(LLVM_INCLUDE_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(LLVM_INCLUDE_UTILS OFF CACHE BOOL "" FORCE)
    set(LLVM_ENABLE_EH ON CACHE BOOL "" FORCE)
    set(LLVM_ENABLE_RTTI ON CACHE BOOL "" FORCE)
    set(LLVM_INSTALL_TOOLCHAIN_ONLY ON CACHE BOOL "" FORCE)
    set(CLANG_ENABLE_ARCMT OFF CACHE BOOL "" FORCE)
    set(CLANG_ENABLE_STATIC_ANALYZER OFF CACHE BOOL "" FORCE)
    set(LLVM_TARGETS_TO_BUILD "None" CACHE STRING "" FORCE)
    add_subdirectory("${NVFLOW_DXC_SOURCE_DIR}" external/dxc EXCLUDE_FROM_ALL)

    if(NOT TARGET dxcompiler OR NOT TARGET dxildll)
        message(FATAL_ERROR "The DXC submodule did not define the expected dxcompiler and dxildll targets")
    endif()
    set(NVFLOW_DXC_PATH "$<TARGET_FILE_DIR:nvflowshadercompiler>/dxcompiler")
else()
    set(NVFLOW_DXC_PATH "")
endif()

add_custom_target(nvflow_dependencies
    DEPENDS
        ${NVFLOW_SLANG_RUNTIME_TARGETS}
        $<$<BOOL:${WIN32}>:dxcompiler>
        $<$<BOOL:${WIN32}>:dxildll>
)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(NVFLOW_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin/$<CONFIG>")
set(NVFLOW_GENERATED_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated/$<CONFIG>")

function(nvflow_target_defaults target)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${NVFLOW_OUTPUT_DIRECTORY}"
        LIBRARY_OUTPUT_DIRECTORY "${NVFLOW_OUTPUT_DIRECTORY}"
        ARCHIVE_OUTPUT_DIRECTORY "${NVFLOW_OUTPUT_DIRECTORY}"
    )

    target_include_directories(${target} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/shared"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflow"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflow/shaders"
    )

    if(MSVC)
        target_compile_options(${target} PRIVATE
            /GR-
            /fp:fast
            /wd4550
            /wd4756
            $<$<BOOL:${NVFLOW_WARNINGS_AS_ERRORS}>:/WX>
        )
    else()
        target_compile_options(${target} PRIVATE
            -fvisibility=hidden
            -fno-exceptions
            -fno-rtti
            -ffast-math
            $<$<BOOL:${NVFLOW_WARNINGS_AS_ERRORS}>:-Werror>
        )
        if(APPLE)
            target_compile_options(${target} PRIVATE
                -fno-finite-math-only
                -Wno-nontrivial-memcall
            )
        endif()
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
            target_compile_options(${target} PRIVATE -msse4)
        endif()
    endif()
endfunction()

file(GLOB_RECURSE NVFLOW_COMMON_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/shared/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/shared/*.h"
)

file(GLOB_RECURSE NVFLOW_SHADER_COMPILER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowshadercompiler/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowshadercompiler/*.h"
)
add_executable(nvflowshadercompiler
    ${NVFLOW_SHADER_COMPILER_SOURCES}
    ${NVFLOW_COMMON_SOURCES}
)
nvflow_target_defaults(nvflowshadercompiler)
target_compile_features(nvflowshadercompiler PRIVATE cxx_std_17)
target_link_libraries(nvflowshadercompiler PRIVATE slang)
add_dependencies(nvflowshadercompiler nvflow_dependencies)
target_include_directories(nvflowshadercompiler PRIVATE
    "${NVFLOW_SLANG_SOURCE_DIR}/prelude"
)

if(WIN32 OR APPLE)
    add_custom_command(TARGET nvflowshadercompiler POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:slang>" "$<TARGET_FILE_DIR:nvflowshadercompiler>"
        VERBATIM
    )
    if(TARGET slang-glslang)
        add_custom_command(TARGET nvflowshadercompiler POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:slang-glslang>"
                "$<TARGET_FILE_DIR:nvflowshadercompiler>"
            VERBATIM
        )
    endif()
    if(WIN32)
        add_custom_command(TARGET nvflowshadercompiler POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:dxcompiler>" "$<TARGET_FILE_DIR:nvflowshadercompiler>"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:dxildll>" "$<TARGET_FILE_DIR:nvflowshadercompiler>"
            VERBATIM
        )
    endif()
endif()

file(GLOB_RECURSE NVFLOW_SHADER_TOOL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowshadertool/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowshadertool/*.h"
)
add_executable(nvflowshadertool
    ${NVFLOW_SHADER_TOOL_SOURCES}
    ${NVFLOW_COMMON_SOURCES}
)
nvflow_target_defaults(nvflowshadertool)
add_dependencies(nvflowshadertool nvflowshadercompiler)

function(nvflow_add_shader_generation custom_target project_name manifest)
    set(generated_base "${NVFLOW_GENERATED_DIRECTORY}/${project_name}")
    file(STRINGS "${manifest}" shader_directives REGEX "computeShader")
    set(outputs)
    set(shader_inputs)

    foreach(directive IN LISTS shader_directives)
        if(directive MATCHES "computeShader\\(\"([^\"]+)\"\\)")
            set(shader_file "${CMAKE_MATCH_1}")
            list(APPEND shader_inputs "${CMAKE_CURRENT_SOURCE_DIR}/source/${project_name}/${shader_file}")
            list(APPEND outputs "${generated_base}/${shader_file}.h")
            list(APPEND outputs "${generated_base}/${shader_file}")
            string(REGEX REPLACE "\\.hlsl$" "_vulkan.hlsl.h" vulkan_header "${shader_file}")
            list(APPEND outputs "${generated_base}/${vulkan_header}")
            if(WIN32)
                string(REGEX REPLACE "\\.hlsl$" "_d3d12.hlsl.h" d3d12_header "${shader_file}")
                list(APPEND outputs "${generated_base}/${d3d12_header}")
            endif()
        endif()
    endforeach()

    add_custom_command(
        OUTPUT ${outputs}
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${generated_base}"
        COMMAND "$<TARGET_FILE:nvflowshadertool>"
            "${NVFLOW_GENERATED_DIRECTORY}"
            "${manifest}"
            "$<TARGET_FILE:nvflowshadercompiler>"
            "${NVFLOW_DXC_PATH}"
            "${CMAKE_CURRENT_SOURCE_DIR}"
        DEPENDS
            nvflowshadercompiler
            nvflowshadertool
            "${manifest}"
            ${shader_inputs}
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        VERBATIM
        COMMAND_EXPAND_LISTS
    )
    add_custom_target(${custom_target} DEPENDS ${outputs})
    set(${custom_target}_OUTPUTS ${outputs} PARENT_SCOPE)
    set(${custom_target}_INCLUDE_DIR "${generated_base}" PARENT_SCOPE)
endfunction()

nvflow_add_shader_generation(
    nvflow_generate_shaders
    nvflow
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflow/NvFlow.nfproj"
)
nvflow_add_shader_generation(
    nvflowext_generate_shaders
    nvflowext
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowext/NvFlowExt.nfproj"
)
nvflow_add_shader_generation(
    nvfloweditor_generate_shaders
    nvfloweditor
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor/NvFlowEditor.nfproj"
)

function(nvflow_add_shared_library target source_dir generated_target public_include)
    file(GLOB_RECURSE target_sources CONFIGURE_DEPENDS
        "${source_dir}/*.cpp"
        "${source_dir}/*.c"
        "${source_dir}/*.h"
    )
    if(target STREQUAL "nvflowext" OR target STREQUAL "nvflowext_rtx")
        file(GLOB_RECURSE cpu_sources CONFIGURE_DEPENDS
            "${source_dir}/cpu/*.cpp"
            "${source_dir}/cpu/*.h"
            "${source_dir}/opt/*.cpp"
            "${source_dir}/opt/*.h"
            "${source_dir}/vulkan/*.cpp"
            "${source_dir}/vulkan/*.h"
        )
        list(APPEND target_sources ${cpu_sources})
    endif()
    list(REMOVE_DUPLICATES target_sources)
    list(APPEND target_sources ${NVFLOW_COMMON_SOURCES})

    add_library(${target} SHARED ${target_sources})
    nvflow_target_defaults(${target})
    add_dependencies(${target} ${generated_target})
    target_include_directories(${target} PRIVATE
        "${public_include}"
        "${${generated_target}_INCLUDE_DIR}"
        "${${generated_target}_INCLUDE_DIR}/shaders"
        "${CMAKE_CURRENT_SOURCE_DIR}/external/vulkan/include"
    )
endfunction()

nvflow_add_shared_library(
    nvflow
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflow"
    nvflow_generate_shaders
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflow"
)
nvflow_add_shared_library(
    nvflow_rtx
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflow"
    nvflow_generate_shaders
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflow"
)

nvflow_add_shared_library(
    nvflowext
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowext"
    nvflowext_generate_shaders
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflowext"
)
target_include_directories(nvflowext PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflowext/shaders"
)
add_dependencies(nvflowext nvflow_rtx)

nvflow_add_shared_library(
    nvflowext_rtx
    "${CMAKE_CURRENT_SOURCE_DIR}/source/nvflowext"
    nvflowext_generate_shaders
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflowext"
)
target_include_directories(nvflowext_rtx PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflowext/shaders"
)
add_dependencies(nvflowext_rtx nvflowext)

if(NOT WIN32)
    foreach(target IN ITEMS nvflow nvflow_rtx nvflowext nvflowext_rtx nvfloweditor)
        if(TARGET ${target})
            target_link_libraries(${target} PRIVATE
                ${CMAKE_DL_LIBS}
                Threads::Threads
            )
        endif()
    endforeach()

endif()

if(NVFLOW_BUILD_EDITOR)
    find_package(Threads REQUIRED)
    file(GLOB_RECURSE NVFLOW_EDITOR_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor/*.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor/*.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui/*.h"
    )
    if(APPLE)
        file(GLOB_RECURSE NVFLOW_EDITOR_APPLE_SOURCES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor/*.mm"
        )
        list(APPEND NVFLOW_EDITOR_SOURCES ${NVFLOW_EDITOR_APPLE_SOURCES})
    endif()
    add_executable(nvfloweditor
        ${NVFLOW_EDITOR_SOURCES}
        ${NVFLOW_COMMON_SOURCES}
    )
    nvflow_target_defaults(nvfloweditor)
    add_dependencies(nvfloweditor
        nvflow
        nvflowext
        nvfloweditor_generate_shaders
    )
    target_include_directories(nvfloweditor PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/nvflowext"
        "${CMAKE_CURRENT_SOURCE_DIR}/source/nvfloweditor"
        "${NVFLOW_GLFW_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui"
        "${nvfloweditor_generate_shaders_INCLUDE_DIR}"
        "${nvfloweditor_generate_shaders_INCLUDE_DIR}/shaders"
    )
    target_link_libraries(nvfloweditor PRIVATE Threads::Threads)

    if(APPLE)
        target_link_libraries(nvfloweditor PRIVATE
            "-framework QuartzCore"
            "-framework AppKit"
        )
    endif()

    add_dependencies(nvfloweditor glfw)
    if(WIN32)
        set(NVFLOW_GLFW_RUNTIME_NAME "glfw3.dll")
    elseif(APPLE)
        set(NVFLOW_GLFW_RUNTIME_NAME "libglfw.3.dylib")
    else()
        set(NVFLOW_GLFW_RUNTIME_NAME "libglfw.so.3")
    endif()
    add_custom_command(TARGET nvfloweditor POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:glfw>"
            "$<TARGET_FILE_DIR:nvfloweditor>/${NVFLOW_GLFW_RUNTIME_NAME}"
        VERBATIM
    )

    if(WIN32)
        add_custom_command(TARGET nvfloweditor POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                $<TARGET_FILE:nvflow>
                $<TARGET_FILE:nvflowext>
                "$<TARGET_FILE_DIR:nvfloweditor>"
            VERBATIM
        )
    endif()

    if(UNIX AND NOT APPLE)
        set_target_properties(nvfloweditor PROPERTIES
            BUILD_RPATH "$ORIGIN"
        )
    elseif(APPLE)
        set_target_properties(nvfloweditor PROPERTIES
            BUILD_RPATH "@loader_path"
        )
        target_link_libraries(nvfloweditor PRIVATE
            "-framework Cocoa"
            "-framework QuartzCore"
        )
        add_dependencies(nvfloweditor MoltenVK)
        add_custom_command(TARGET nvfloweditor POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:MoltenVK>"
                "$<TARGET_FILE_DIR:nvfloweditor>/libMoltenVK.dylib"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                $<TARGET_FILE:nvflow>
                $<TARGET_FILE:nvflowext>
                "$<TARGET_FILE_DIR:nvfloweditor>"
            VERBATIM
        )
    endif()
endif()

if(APPLE)
    add_dependencies(nvflowext MoltenVK)
endif()

foreach(target IN ITEMS nvflow nvflow_rtx nvflowext nvflowext_rtx)
    target_link_libraries(${target} PRIVATE Threads::Threads)
endforeach()

if(UNIX)
    foreach(target IN ITEMS nvflow nvflow_rtx nvflowext nvflowext_rtx nvfloweditor)
        if(TARGET ${target})
            set_target_properties(${target} PROPERTIES
                BUILD_RPATH "$<$<NOT:$<PLATFORM_ID:Darwin>>:$ORIGIN>;$<$<PLATFORM_ID:Darwin>:@loader_path>"
                INSTALL_RPATH "$<$<NOT:$<PLATFORM_ID:Darwin>>:$ORIGIN>;$<$<PLATFORM_ID:Darwin>:@loader_path>"
            )
        endif()
    endforeach()
endif()
