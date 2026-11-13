#include <Uefi.h>
extern "C" {
    #include <Library/UefiLib.h>
    #include <Protocol/GraphicsOutput.h>
}

namespace renderer
{
    EFI_STATUS presentBuffer(EFI_GRAPHICS_OUTPUT_PROTOCOL* graphicsOutProt, EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN width, UINTN height)
    {
        return graphicsOutProt->Blt(
            graphicsOutProt,
            *frameBfr,
            EfiBltBufferToVideo,
            0, 0, 0, 0,
            width, height,
            0
        );
    }
}