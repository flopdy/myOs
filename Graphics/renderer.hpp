#pragma once

#include <Uefi.h>
extern "C" {
    #include <Protocol/GraphicsOutput.h>
}

namespace renderer
{
    struct displayRect
    {
        UINTN x;
        UINTN y;
        UINTN w;
        UINTN h;
        EFI_GRAPHICS_OUTPUT_BLT_PIXEL col;
    };

    EFI_STATUS presentBuffer(EFI_GRAPHICS_OUTPUT_PROTOCOL* graphicsOutProt, EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr);
    EFI_STATUS renderRectangle(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN frameBfrWidth, UINTN frameBfrHeight, UINTN rWidth, UINTN rHeight, UINTN rX, UINTN rY, EFI_GRAPHICS_OUTPUT_BLT_PIXEL rCol);
    EFI_STATUS renderDisplayRect(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN frameBfrWidth, UINTN frameBfrHeight, displayRect rect);
}