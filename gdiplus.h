#ifndef GDIPLUS_H
#define GDIPLUS_H

#include <windows.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* GpBitmap;
typedef void* GpImage;
typedef void* GdiplusToken;

typedef enum {
    Ok = 0,
    GenericError = 1
} GpStatus;

typedef struct {
    unsigned int GdiplusVersion;
    void* DebugEventCallback;
    int SuppressBackgroundThread;
    int SuppressExternalCodecs;
} GdiplusStartupInput;

typedef struct {
    void* NotificationHook;
    void* NotificationUnhook;
} GdiplusStartupOutput;

typedef struct {
    CLSID Clsid;
    WCHAR* Format;
    WCHAR* CodecName;
    WCHAR* DllName;
    WCHAR* FormatDescription;
    WCHAR* FilenameExtension;
    WCHAR* MimeType;
    unsigned int Flags;
    unsigned int Version;
    unsigned int SigCount;
    unsigned int SigSize;
    unsigned char* SigPattern;
    unsigned char* SigMask;
} ImageCodecInfo;

GpStatus WINAPI GdiplusStartup(GdiplusToken* token, const GdiplusStartupInput* input, GdiplusStartupOutput* output);
void WINAPI GdiplusShutdown(GdiplusToken token);
GpStatus WINAPI GdipCreateBitmapFromHBITMAP(HBITMAP hbm, HPALETTE hpal, GpBitmap** bitmap);
GpStatus WINAPI GdipSaveImageToFile(GpImage* image, const WCHAR* filename, const CLSID* clsidEncoder, const void* encoderParams);
GpStatus WINAPI GdipDisposeImage(GpImage* image);
GpStatus WINAPI GetImageEncodersSize(UINT* numEncoders, UINT* size);
GpStatus WINAPI GetImageEncoders(UINT numEncoders, UINT size, ImageCodecInfo* encoders);

#ifdef __cplusplus
}
#endif

#endif // GDIPLUS_H
