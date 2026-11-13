#pragma once

#include <Uefi.h>
extern "C" {
    #include <Protocol/GraphicsOutput.h>
}

namespace renderer
{
    EFI_STATUS presentBuffer(EFI_GRAPHICS_OUTPUT_PROTOCOL* graphicsOutProt, EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN width, UINTN height);
}