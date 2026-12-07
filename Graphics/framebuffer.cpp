#include <Uefi.h>
extern "C" {
    #include <Library/UefiBootServicesTableLib.h>
    #include <Protocol/GraphicsOutput.h>
}

namespace framebuffer
{
    EFI_STATUS initFramebuffer(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** screenBuffer, UINTN pixelCount, EFI_GRAPHICS_OUTPUT_BLT_PIXEL initColour)
    {
        UINTN bfrSize = pixelCount * sizeof(EFI_GRAPHICS_OUTPUT_BLT_PIXEL);

        EFI_STATUS allocateStatus = gBS->AllocatePool(
            EfiLoaderData,
            bfrSize,
            (VOID**)screenBuffer
        );

        if (EFI_ERROR(allocateStatus))
        {
            return allocateStatus;
        }

        for (UINTN i = 0; i < pixelCount; i++)
        {
            (*screenBuffer)[i].Reserved = initColour.Reserved;
            (*screenBuffer)[i].Blue = initColour.Blue;
            (*screenBuffer)[i].Green = initColour.Green;
            (*screenBuffer)[i].Red = initColour.Red;
        }

        return EFI_SUCCESS;
    }

    void freeFramebuffer(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr)
    {
        gBS->FreePool(*frameBfr);
    }
}