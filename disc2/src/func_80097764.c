/* identical to func_800977AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s32 D_800C39D8;
extern void (*D_800C3970)(s32);
extern s32 D_800C39A4;
extern s32 D_800C39D0;

s32 func_800969DC(void *, s32);

s32 func_80097764(u8 *arg0) {
    s32 v0;
    s32 a1;

    if (D_800C39D8 != 0) {
        D_800C3970(*(s32 *)(arg0 + 0xC) + 0x1E0);
        D_800C3970(*(s32 *)(arg0 + 0xC) + 0x2D0);
    }
    a1 = 0;
    if (arg0[0x36] == 0) {
        a1 = D_800C39A4;
    }
    v0 = func_800969DC(arg0, a1);
    if (v0 < 0) {
        return v0;
    }
    if ((v0 & 0xF0) == 0) {
        return -9;
    }
    if ((D_800C39D0 = (v0 & 0xF) * 2) == 0) {
        D_800C39D0 = 0x20;
    }
    return 0;
}
