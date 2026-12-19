typedef struct { s16 x,y,w,h; } Rect9040C;
extern u8 gDebugPrintLevel; extern s16 gGpuScreenW; extern s16 gGpuScreenH;
extern void (*gGpuPrintf)(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 D_80012590, D_8001259C, D_800125B0;
void func_8009040C(s32 arg0, Rect9040C *arg1) {
    void *var_a0;
    s32 buf[2];
    switch (gDebugPrintLevel) {
    case 1: {
        s32 w = arg1->w;
        s32 x, y, h;
        if (gGpuScreenW < w) var_a0 = &D_80012590;
        else {
            x = arg1->x;
            if (gGpuScreenW < (w + x)) var_a0 = &D_80012590;
            else {
                y = arg1->y;
                if (y > gGpuScreenH) var_a0 = &D_80012590;
                else {
                    h = arg1->h;
                    if (gGpuScreenH < (y + h)) var_a0 = &D_80012590;
                    else if (w <= 0) var_a0 = &D_80012590;
                    else if (x < 0) var_a0 = &D_80012590;
                    else if (y < 0) var_a0 = &D_80012590;
                    else if (h <= 0) var_a0 = &D_80012590;
                    else return;
                }
            }
        }
        break;
    }
    case 2: var_a0 = &D_800125B0; break;
    default: return;
    }
    ((void (*)(void *, s32))gGpuPrintf)(var_a0, arg0);
    checkrect_tail4(arg1, *buf);
}
