#include <windows.h>
#include <stdio.h>
#include <wchar.h>
#include <stdlib.h>
#include "gdiplus.h"

// Hardcoded CLSID for PNG encoder
const CLSID CLSID_PNG = {0x557cf406, 0x1a04, 0x11d3,
    {0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e}};

int main(void) {
    GdiplusStartupInput gdiplusStartupInput = {1, NULL, 0, 0};
    GdiplusToken gdiplusToken;

    if (GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL) != Ok) {
        printf("Failed to initialize GDI+\n");
        return 1;
    }

    printf("Press 'X' to capture the screen, ESC to exit...\n");

    while (1) {
        if (GetAsyncKeyState('X') & 0x8000) {
            int width = GetSystemMetrics(SM_CXSCREEN);
            int height = GetSystemMetrics(SM_CYSCREEN);

            HDC hScreenDC = GetDC(NULL);
            HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
            HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, width, height);
            HBITMAP hOldBitmap = (HBITMAP)SelectObject(hMemoryDC, hBitmap);

            BitBlt(hMemoryDC, 0, 0, width, height, hScreenDC, 0, 0, SRCCOPY);

            SelectObject(hMemoryDC, hOldBitmap);
            DeleteDC(hMemoryDC);
            ReleaseDC(NULL, hScreenDC);

            GpBitmap* pBitmap = NULL;
            if (GdipCreateBitmapFromHBITMAP(hBitmap, NULL, &pBitmap) != Ok) {
                printf("Failed to create GpBitmap\n");
                DeleteObject(hBitmap);
                GdiplusShutdown(gdiplusToken);
                return 1;
            }

            if (GdipSaveImageToFile((GpImage*)pBitmap, L"screenshot.png", &CLSID_PNG, NULL) != Ok) {
                printf("Failed to save image\n");
                GdipDisposeImage((GpImage*)pBitmap);
                DeleteObject(hBitmap);
                GdiplusShutdown(gdiplusToken);
                return 1;
            }

            printf("Screenshot saved as screenshot.png\n");

            GdipDisposeImage((GpImage*)pBitmap);
            DeleteObject(hBitmap);

            Sleep(500);  // debounce to avoid multiple captures on a single key press
        }

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            printf("Exiting...\n");
            break;
        }

        Sleep(50);  // small delay to reduce CPU usage
    }

    GdiplusShutdown(gdiplusToken);
    return 0;
}
