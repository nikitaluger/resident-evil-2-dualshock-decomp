/* identical to func_8009040C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s16 x,y,w,h; } Rect9040C;
extern u8 D_800B26BE; extern s16 D_800B26C0; extern s16 D_800B26C2;
extern void (*D_800B26B8)(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern u8 D_80012590, D_8001259C, D_800125B0;
void func_800903C4(s32 arg0, Rect9040C *arg1) {
    void *var_a0;
    s32 buf[2];
    switch (D_800B26BE) {
    case 1: {
        s32 w = arg1->w;
        s32 x, y, h;
        if (D_800B26C0 < w) var_a0 = &D_80012590;
        else {
            x = arg1->x;
            if (D_800B26C0 < (w + x)) var_a0 = &D_80012590;
            else {
                y = arg1->y;
                if (y > D_800B26C2) var_a0 = &D_80012590;
                else {
                    h = arg1->h;
                    if (D_800B26C2 < (y + h)) var_a0 = &D_80012590;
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
    ((void (*)(void *, s32))D_800B26B8)(var_a0, arg0);
    checkrect_tail4(arg1, *buf);
}
