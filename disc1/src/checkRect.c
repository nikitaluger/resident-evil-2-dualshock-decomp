typedef struct { s16 x,y,w,h; } GpuRect;
extern u8 gDebugPrintLevel; extern s16 gGpuScreenW; extern s16 gGpuScreenH;
extern void (*gGpuPrintf)(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 gBadRectMsg, gRectCoordMsg, gNameMsg;
/**
 * Debug-prints a RECT for the GPU image routines (LoadImage/StoreImage/ClearImage). At debug level 1
 * it prints "<name>:bad RECT.(x,y)-(w,h)" when the rectangle is off-screen or empty, and nothing when
 * it is valid; at level 2 it prints "<name>:(x,y)-(w,h)" for every rectangle.
 */
void checkRect(s32 name, GpuRect *rect) {
    void *fmt;
    s32 buf[2];
    switch (gDebugPrintLevel) {
    case 1: {
        s32 width = rect->w;
        s32 x, y, height;
        if (gGpuScreenW < width) fmt = &gBadRectMsg;
        else {
            x = rect->x;
            if (gGpuScreenW < (width + x)) fmt = &gBadRectMsg;
            else {
                y = rect->y;
                if (y > gGpuScreenH) fmt = &gBadRectMsg;
                else {
                    height = rect->h;
                    if (gGpuScreenH < (y + height)) fmt = &gBadRectMsg;
                    else if (width <= 0) fmt = &gBadRectMsg;
                    else if (x < 0) fmt = &gBadRectMsg;
                    else if (y < 0) fmt = &gBadRectMsg;
                    else if (height <= 0) fmt = &gBadRectMsg;
                    else return;
                }
            }
        }
        break;
    }
    case 2: fmt = &gNameMsg; break;
    default: return;
    }
    ((void (*)(void *, s32))gGpuPrintf)(fmt, name);
    checkrect_tail4(rect, *buf);
}
