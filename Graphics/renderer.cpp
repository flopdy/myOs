#include <Uefi.h>
#include "renderer.hpp"
extern "C" {
    #include <Protocol/GraphicsOutput.h>
}

UINTN coordToIndex(UINTN x, UINTN y, UINTN horizontalCount)
{
    return (y * horizontalCount) + x;
}

namespace renderer
{
    EFI_STATUS presentBuffer(EFI_GRAPHICS_OUTPUT_PROTOCOL* graphicsOutProt, EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr)
    {
        return graphicsOutProt->Blt(
            graphicsOutProt,
            *frameBfr,
            EfiBltBufferToVideo,
            0, 0, 0, 0,
            graphicsOutProt->Mode->Info->HorizontalResolution, graphicsOutProt->Mode->Info->VerticalResolution,
            0
        );
    }

    EFI_STATUS renderRectangle(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN frameBfrWidth, UINTN frameBfrHeight, UINTN rWidth, UINTN rHeight, UINTN rX, UINTN rY, EFI_GRAPHICS_OUTPUT_BLT_PIXEL rCol)
    {
        if (rX >= frameBfrWidth ||
            rY >= frameBfrHeight ||
            rWidth > frameBfrWidth - rX ||
            rHeight > frameBfrHeight - rY)
        {
            return EFI_ABORTED;
        }

        for (UINTN y = 0; y < rHeight; y++)
        {
            for (UINTN x = 0; x < rWidth; x++)
            {
                UINTN i = coordToIndex(rX + x, rY + y, frameBfrWidth);

                (*frameBfr)[i].Blue = rCol.Blue;
                (*frameBfr)[i].Green = rCol.Green;
                (*frameBfr)[i].Red = rCol.Red;
                (*frameBfr)[i].Reserved = rCol.Reserved;
            }
        }

        return EFI_SUCCESS;
    }

    EFI_STATUS renderDisplayRect(EFI_GRAPHICS_OUTPUT_BLT_PIXEL** frameBfr, UINTN frameBfrWidth, UINTN frameBfrHeight, displayRect rect)
    {
        UINTN rHeight = rect.h;
        UINTN rWidth = rect.w;
        UINTN rX = rect.x;
        UINTN rY = rect.y;
        EFI_GRAPHICS_OUTPUT_BLT_PIXEL rCol = rect.col;

        for (UINTN y = 0; y < rHeight; y++)
        {
            for (UINTN x = 0; x < rWidth; x++)
            {
                UINTN i = coordToIndex(rX + x, rY + y, frameBfrWidth);

                (*frameBfr)[i].Blue = rCol.Blue;
                (*frameBfr)[i].Green = rCol.Green;
                (*frameBfr)[i].Red = rCol.Red;
                (*frameBfr)[i].Reserved = rCol.Reserved;
            }
        }

        return EFI_SUCCESS;
    }

    // for (UINTN y = 0; y < rHeight; y++)
    // {
    //     for (UINTN x = 0; x < rWidth; x++)
    //     {
    //         UINTN i = 0;

    //         if (y == 0)
    //         {
    //             // top strip
    //             i = coordToIndex(x, rY, frameBfrWidth);
    //         }
    //         else if (y == rHeight-1)
    //         {
    //             // bottom strip
                
    //         }

    //         UINTN i = 

    //         (*frameBfr)[i].Blue = rCol.Blue;
    //         (*frameBfr)[i].Green = rCol.Green;
    //         (*frameBfr)[i].Red = rCol.Red;
    //         (*frameBfr)[i].Reserved = rCol.Reserved;
    //     }
    // }
}