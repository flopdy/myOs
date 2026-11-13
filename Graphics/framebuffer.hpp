#pragma once

#include <Uefi.h>
extern "C" {
    #include <Protocol/GraphicsOutput.h>
}

namespace framebuffer
{
    EFI_STATUS initFramebuffer(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** screenBuffer, UINTN pixelCount, EFI_GRAPHICS_OUTPUT_BLT_PIXEL initColour);

    void freeFramebuffer(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr);
}