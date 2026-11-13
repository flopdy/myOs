#include <Uefi.h>
#include "framebuffer.hpp"
#include "renderer.hpp"
extern "C" {
    #include <Library/UefiLib.h>
    #include <Library/UefiBootServicesTableLib.h>
    #include <Library/BaseMemoryLib.h>
    #include <Protocol/GraphicsOutput.h>
}

/*
    to build via bash:
        cd /home/flopdy/uefi-test/
        ./build.sh
        ./run.sh
*/

/*
    to build manually:
        cd /home/flopdy/repos/myOs/edk2/
        . edksetup.sh
        build -p MyOsPkg/MyOsPkg.dsc -a X64 -t GCC -b DEBUG
    output is in /home/flopdy/repos/myOs/edk2/Build/MyOs/DEBUG_GCC/X64/MyOs.efi
*/



// struct displayRect
// {

// }

void stallSecs(float secs)
{
    gBS->Stall(secs * 1000000);
}

void clearScreen()
{
    gST->ConOut->ClearScreen(gST->ConOut);
}

void setCursorPos(UINTN col, UINTN row)
{
    gST->ConOut->SetCursorPosition(
        gST->ConOut,
        col,
        row
    );
}

int attributeColour(int text, int back)
{
    return (text | (back << 4));
}

void setCursorAttribute(int attribute)
{
    gST->ConOut->SetAttribute(
        gST->ConOut,
        attribute
    );
}

EFI_STATUS EFIAPI UefiMain(
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE* SystemTable
)
{
    // graphics output protocol
    EFI_GRAPHICS_OUTPUT_PROTOCOL* gop;
    // get the relevant protocol
    EFI_STATUS locateStatus = gBS->LocateProtocol(
        &gEfiGraphicsOutputProtocolGuid,
        nullptr,
        (VOID**)&gop
    );
    
    if (EFI_ERROR(locateStatus))
    {
        Print((CHAR16*)L"There was an error locating the graphics protocol.\n");
        Print((CHAR16*)L"%r\n", locateStatus);
        
        stallSecs(3);
        return EFI_SUCCESS;
    }

    // UINTN horizontalRes = gop->Mode->Info->HorizontalResolution;
    // UINTN verticalRes = gop->Mode->Info->VerticalResolution;
    // UINTN frameBfrSize = gop->Mode->FrameBufferSize;
    // UINTN pixelsPerScanLine = gop->Mode->Info->PixelsPerScanLine;
    // 
    // EFI_GRAPHICS_PIXEL_FORMAT pixelFormat = gop->Mode->Info->PixelFormat;
    // CHAR16* pixelFormatStr = (CHAR16*)L"Uknown";
    // switch (pixelFormat)
    // {
    //     case PixelRedGreenBlueReserved8BitPerColor:
    //     {
    //         pixelFormatStr = (CHAR16*)L"RGB";
    //         break;
    //     }

    //     case PixelBlueGreenRedReserved8BitPerColor:
    //     {
    //         pixelFormatStr = (CHAR16*)L"BGR";
    //         break;
    //     }

    //     case PixelBitMask:
    //     {
    //         pixelFormatStr = (CHAR16*)L"PixelBitMask";
    //         break;
    //     }

    //     case PixelBltOnly:
    //     {
    //         pixelFormatStr = (CHAR16*)L"PixelBltOnly";
    //         break;
    //     }

    //     case PixelFormatMax:
    //     {
    //         pixelFormatStr = (CHAR16*)L"PixelFormatMax";
    //         break;
    //     }
    // }

    clearScreen();
    setCursorPos(0,0);

    setCursorAttribute(attributeColour(EFI_WHITE, EFI_BLUE));
    Print((CHAR16*)L"\n");
    Print((CHAR16*)L"|-------------------------------|\n");
    Print((CHAR16*)L"|                               |\n");
    Print((CHAR16*)L"|    m   m Yy yY oOOOo sSSSS    |\n");
    Print((CHAR16*)L"|    Mm mM  YyY  O   O S        |\n");
    Print((CHAR16*)L"|    M M M   Y   O   O sSSSs    |\n");
    Print((CHAR16*)L"|    M M M   Y   O   O     S    |\n");
    Print((CHAR16*)L"|    M M M   Y   oOOOo SSSSs    |\n");
    Print((CHAR16*)L"|                               |\n");
    Print((CHAR16*)L"|-------------------------------|\n");
    Print((CHAR16*)L"\n");

    // setCursorAttribute(attributeColour(EFI_WHITE, EFI_BLACK));
    // Print((CHAR16*)L"             INFO\n");
    // Print((CHAR16*)L"Horizontal Resolution :    %u\n", horizontalRes);
    // Print((CHAR16*)L"Vertical   Res        :    %u\n", verticalRes);
    // Print((CHAR16*)L"Frame Buffer     Size :    %u\n", frameBfrSize);
    // Print((CHAR16*)L"Pixels Per Scan  Line :    %u\n", pixelsPerScanLine);
    // Print((CHAR16*)L"Pixel Format     Type :    %s\n", pixelFormatStr);
    // Print((CHAR16*)L"\n");

    // stallSecs(1);
    // Print((CHAR16*)L"Attempting graphics display...\n");
    // stallSecs(1);

    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL black{0,0,0,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL red{0,0,255,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL green{0,255,0,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL blue{255,0,0,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL cyan{255,255,0,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL yellow{0,255,255,0};
    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL pink{255,0,255,0};

    // EFI_GRAPHICS_OUTPUT_BLT_PIXEL* colours[6] = {&red, &green, &blue, &cyan, &yellow, &pink};

    // array of pixels
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* frameBfr;
    
    // fill array of pixels
    EFI_STATUS initFrameBfrStatus = framebuffer::initFramebuffer(
        &frameBfr,
        gop->Mode->Info->HorizontalResolution * gop->Mode->Info->VerticalResolution,
        EFI_GRAPHICS_OUTPUT_BLT_PIXEL{59,30,46,0}
    );
    if (EFI_ERROR(initFrameBfrStatus))
    {
        Print((CHAR16*)L"There was an error initiating the framebuffer.\n");
        Print((CHAR16*)L"%r\n", initFrameBfrStatus);        
        stallSecs(3);
        return EFI_SUCCESS;
    }

    // frameBfr[horizontalRes*15 + 15] = EFI_GRAPHICS_OUTPUT_BLT_PIXEL{244,145,255,0};
    // frameBfr[horizontalRes*14 + 14] = EFI_GRAPHICS_OUTPUT_BLT_PIXEL{244,145,255,0};
    // frameBfr[horizontalRes*14 + 15] = EFI_GRAPHICS_OUTPUT_BLT_PIXEL{244,145,255,0};
    // frameBfr[horizontalRes*15 + 14] = EFI_GRAPHICS_OUTPUT_BLT_PIXEL{244,145,255,0};


    // display array of pixels
    EFI_STATUS presentStatus = renderer::presentBuffer(gop, &frameBfr, gop->Mode->Info->HorizontalResolution, gop->Mode->Info->VerticalResolution);
    if (EFI_ERROR(presentStatus))
    {
        Print((CHAR16*)L"There was an error presenting the framebuffer.\n");
        Print((CHAR16*)L"%r\n", presentStatus);     
        stallSecs(3);
        return EFI_SUCCESS;
    }

    stallSecs(3);
    
    framebuffer::freeFramebuffer(&frameBfr);
    return EFI_SUCCESS;









    // for (auto col : colours)
    // {
    //     EFI_STATUS graphicsTestStatus = gop->Blt(
    //         gop,
    //         col,
    //         EfiBltVideoFill,
    //         0, 0, 0, 0,
    //         horizontalRes, verticalRes, 0
    //     );

    //     if (EFI_ERROR(graphicsTestStatus))
    //     {
    //         Print((CHAR16*)L"There was an error displaying graphics.\n");
    //         Print((CHAR16*)L"%r\n", graphicsTestStatus);
            
    //         stallSecs(3);
    //         return EFI_SUCCESS;
    //     }

    //     stallSecs(0.5);
    // }


    // UINTN screenCenterX = horizontalRes / 2;
    // UINTN screenCenterY = verticalRes / 2;

    // // rectangle
    // UINTN rectWidth = verticalRes/5;
    // UINTN rectHeight = rectWidth;
    // float rectX = screenCenterX - rectWidth/2;
    // float rectY = screenCenterY - rectHeight/2;
    // float rectXV = 250.0f; // px/s
    // float rectYV = 250.0f;
    // UINTN rectCurColourIndex = 0;

    // // 30fps
    // float framePause = (float)(1.0f/180.0f);
    // // how long we've been doing this silly thing for
    // float timeSpent = 0.0f;
    // while (timeSpent < 25.0f)
    // {
    //     // black bg
    //     gop->Blt(
    //         gop,
    //         &black,
    //         EfiBltVideoFill,
    //         0, 0, 0, 0,
    //         horizontalRes, verticalRes, 0
    //     );
        
    //     rectX += rectXV * framePause;
    //     rectY += rectYV * framePause;

    //     bool collided = false;
    //     // left side
    //     if (rectX <= 0)
    //     {
    //         rectXV *=-1;
    // for (auto col : colours)
    // {
    //     EFI_STATUS graphicsTestStatus = gop->Blt(
    //         gop,
    //         col,
    //         EfiBltVideoFill,
    //         0, 0, 0, 0,
    //         horizontalRes, verticalRes, 0
    //     );

    //     if (EFI_ERROR(graphicsTestStatus))
    //     {
    //         Print((CHAR16*)L"There was an error displaying graphics.\n");
    //         Print((CHAR16*)L"%r\n", graphicsTestStatus);
            
    //         stallSecs(3);
    //         return EFI_SUCCESS;
    //     }

    //     stallSecs(0.5);
    // }


    // UINTN screenCenterX = horizontalRes / 2;
    // UINTN screenCenterY = verticalRes / 2;

    // // rectangle
    // UINTN rectWidth = verticalRes/5;
    // UINTN rectHeight = rectWidth;
    // float rectX = screenCenterX - rectWidth/2;
    // float rectY = screenCenterY - rectHeight/2;
    // float rectXV = 250.0f; // px/s
    // float rectYV = 250.0f;
    // UINTN rectCurColourIndex = 0;

    // // 30fps
    // float framePause = (float)(1.0f/180.0f);
    // // how long we've been doing this silly thing for
    // float timeSpent = 0.0f;
    // while (timeSpent < 25.0f)
    // {
    //     // black bg
    //     gop->Blt(
    //         gop,
    //         &black,
    //         EfiBltVideoFill,
    //         0, 0, 0, 0,
    //         horizontalRes, verticalRes, 0
    //     );
        
    //     rectX += rectXV * framePause;
    //     rectY += rectYV * framePause;

    //     bool collided = false;
    //     // left side
    //     if (rectX <= 0)
    //     {
    //         rectXV *=-1;
    //         collided = true;
    //     }
    //     // right side
    //     if (rectX + rectWidth >= horizontalRes)
    //     {
    //         rectXV *=-1;
    //         collided = true;
    //     }
    //     // bottom side
    //     if (rectY + rectHeight >= verticalRes)
    //     {
    //         rectYV *=-1;
    //         collided = true;
    //     }
    //     // top side
    //     if (rectY <= 0)
    //     {
    //         rectYV *=-1;
    //         collided = true;
    //     }

    //     if (collided)
    //     {
    //         if (rectCurColourIndex != sizeof(colours)/sizeof(colours[0]) - 1)
    //         {
    //             rectCurColourIndex++;
    //         }
    //         else
    //         {
    //             rectCurColourIndex = 0;
    //         }
    //     }

    //     // draw rect
    //     gop->Blt(
    //         gop,
    //         colours[rectCurColourIndex],
    //         EfiBltVideoFill,
    //         0, 0,
    //         rectX, rectY,
    //         rectWidth, rectHeight,
    //         0
    //     );

    //     stallSecs(framePause);
    //     timeSpent += framePause;
    // }

    // clearScreen();
    // setCursorPos(0,0);
    // Print((CHAR16*)L"Graphics display success!\n");

    // stallSecs(2.5);
    //         collided = true;
    //     }
    //     // right side
    //     if (rectX + rectWidth >= horizontalRes)
    //     {
    //         rectXV *=-1;
    //         collided = true;
    //     }
    //     // bottom side
    //     if (rectY + rectHeight >= verticalRes)
    //     {
    //         rectYV *=-1;
    //         collided = true;
    //     }
    //     // top side
    //     if (rectY <= 0)
    //     {
    //         rectYV *=-1;
    //         collided = true;
    //     }

    //     if (collided)
    //     {
    //         if (rectCurColourIndex != sizeof(colours)/sizeof(colours[0]) - 1)
    //         {
    //             rectCurColourIndex++;
    //         }
    //         else
    //         {
    //             rectCurColourIndex = 0;
    //         }
    //     }

    //     // draw rect
    //     gop->Blt(
    //         gop,
    //         colours[rectCurColourIndex],
    //         EfiBltVideoFill,
    //         0, 0,
    //         rectX, rectY,
    //         rectWidth, rectHeight,
    //         0
    //     );

    //     stallSecs(framePause);
    //     timeSpent += framePause;
    // }

    // clearScreen();
    // setCursorPos(0,0);
    // Print((CHAR16*)L"Graphics display success!\n");

    // stallSecs(2.5);

    /*
    // array of 256 CHAR16s, which gives space for 255 chars (and a \0 terminator at the end)
    CHAR16 commandBuffer[256] = {0};
    // current index of the commandBuffer
    UINTN commandIndex = 0;
    // length of commandBuffer
    UINTN commandBufferCharCount = sizeof(commandBuffer)/sizeof(commandBuffer[0]);

    bool running = true;
    while (running)
    {
        EFI_INPUT_KEY key;
        EFI_STATUS keyStatus = gST->ConIn->ReadKeyStroke(gST->ConIn, &key);

        if (!EFI_ERROR(keyStatus))
        {
            UINT16 scanCode = key.ScanCode;
            UINT16 unicodeChar = key.UnicodeChar;

            if (unicodeChar == L'\r')
            {
                // return key

                // new line
                Print((CHAR16*)L"\n\r");

                // clear buffer
                ZeroMem(commandBuffer, sizeof(commandBuffer));
                commandIndex = 0;
            }
            else if (unicodeChar == L'\b')
            {
                if (commandIndex > 0)
                {
                    // backspace key
                    setCursorAttribute(attributeColour(EFI_WHITE, EFI_RED));

                    // print back
                    Print((CHAR16*)L"\b");

                    // remove previous entry
                    commandIndex--; // back one index
                    commandBuffer[commandIndex] = 0;
                }
            }
            else if (scanCode ==  0 && commandIndex < commandBufferCharCount - 1)
            {
                // normal character
                setCursorAttribute(attributeColour(EFI_WHITE, EFI_GREEN));

                // add char to buffer
                commandBuffer[commandIndex] = unicodeChar;
                commandIndex++;

                // print char
                Print((CHAR16*)L"%c", key.UnicodeChar);
            }
        }

        // 30fps
        stallSecs((float)(1.0f/30.0f));
    }

    // stallSecs(5);

    // Print((CHAR16*)L"press key to exit ...\n");
    // EFI_INPUT_KEY key;
    // SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key);
    */

    return EFI_SUCCESS;
}