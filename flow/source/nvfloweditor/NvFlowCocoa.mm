#include "NvFlowCocoa.h"

#import <AppKit/AppKit.h>
#import <QuartzCore/CAMetalLayer.h>

void* NvFlowCocoa_getWindowView(void* window)
{
    NSWindow* nsWindow = (NSWindow*)window;
    NSView* contentView = nsWindow.contentView;

    // MoltenVK's macOS surface requires a CAMetalLayer-backed NSView.
    contentView.wantsLayer = YES;

    if (![contentView.layer isKindOfClass:[CAMetalLayer class]])
    {
        contentView.layer = [CAMetalLayer layer];
    }

    contentView.layer.contentsScale = 1.0;

    return (__bridge void*)contentView;
}
