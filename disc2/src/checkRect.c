/* identical to func_8009040C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s16 x,y,w,h; } Rect9040C;
extern u8 gDebugLevel; extern s16 g_screenWidth; extern s16 g_screenHeight;
extern void (*g_gpuDebugPrintf)(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 g_rectBadFormat, g_rectCoordFormat, g_rectNameFormat;
/**
 * Debug check for the GPU image-transfer wrappers: at debug level 1 it prints the caller's name and
 * the RECT coordinates when the rectangle is off-screen or empty, and at level 2 it prints every RECT.
 * It does nothing at any other level.
 */
void checkRect(s32 name, Rect9040C *rect) {
    void *format;
    s32 printfArg[2];
    switch (gDebugLevel) {
    case 1: {
        s32 w = rect->w;
        s32 x, y, h;
        if (g_screenWidth < w) format = &g_rectBadFormat;
        else {
            x = rect->x;
            if (g_screenWidth < (w + x)) format = &g_rectBadFormat;
            else {
                y = rect->y;
                if (y > g_screenHeight) format = &g_rectBadFormat;
                else {
                    h = rect->h;
                    if (g_screenHeight < (y + h)) format = &g_rectBadFormat;
                    else if (w <= 0) format = &g_rectBadFormat;
                    else if (x < 0) format = &g_rectBadFormat;
                    else if (y < 0) format = &g_rectBadFormat;
                    else if (h <= 0) format = &g_rectBadFormat;
                    else return;
                }
            }
        }
        break;
    }
    case 2: format = &g_rectNameFormat; break;
    default: return;
    }
    ((void (*)(void *, s32))g_gpuDebugPrintf)(format, name);
    checkrect_tail4(rect, *printfArg);
}
