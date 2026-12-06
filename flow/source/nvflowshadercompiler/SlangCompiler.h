// SPDX-FileCopyrightText: Copyright (c) 2014-2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
// SPDX-License-Identifier: BSD-3-Clause
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions
// are met:
//  * Redistributions of source code must retain the above copyright
//    notice, this list of conditions and the following disclaimer.
//  * Redistributions in binary form must reproduce the above copyright
//    notice, this list of conditions and the following disclaimer in the
//    documentation and/or other materials provided with the distribution.
//  * Neither the name of NVIDIA CORPORATION nor the names of its
//    contributors may be used to endorse or promote products derived
//    from this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS ''AS IS'' AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
// PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
// CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
// EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
// PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
// PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
// OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include "SlangShader.h"
#include "NvFlowContext.h"

#include <slang.h>

#include <string>
#include <vector>

#include <slang-cpp-types.h>
#include <slang-com-helper.h>
#include <slang-com-ptr.h>

namespace nvflow
{
class SlangCompiler
{
public:
    ~SlangCompiler();

    bool compileFile(const char* source,
                     const char* destinaction,
                     const char* variableName,
                     const char* dxcPath,
                     size_t numIncludePaths,
                     const char** includePaths,
                     NvFlowContextApi contextApi);
    bool compile(const char* codeString, const char* dxcPath, std::vector<std::string> includePaths, NvFlowContextApi contextApi);

    std::vector<ShaderParameter> getShaderParameters() const
    {
        if (shader_)
        {
            return shader_->parameters;
        }
        return {};
    }

    NvFlowUint3 getThreadGroupSize() const
    {
        if (shader_)
        {
            return {
                shader_->computeShader.threadGroupSizeX,
                shader_->computeShader.threadGroupSizeY,
                shader_->computeShader.threadGroupSizeZ
            };
        }
        return {};
    }

private:
    Shader* shader_ = nullptr;
};
}
