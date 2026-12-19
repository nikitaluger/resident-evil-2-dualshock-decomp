extern s32 D_800C3A1C;
extern void (*D_800C39B4)(s32);
extern s32 D_800C39E8;
extern s32 D_800C3A14;

s32 func_80096A24(void *, s32);

s32 func_800977AC(u8 *arg0) {
    s32 v0;
    s32 a1;

    if (D_800C3A1C != 0) {
        D_800C39B4(*(s32 *)(arg0 + 0xC) + 0x1E0);
        D_800C39B4(*(s32 *)(arg0 + 0xC) + 0x2D0);
    }
    a1 = 0;
    if (arg0[0x36] == 0) {
        a1 = D_800C39E8;
    }
    v0 = func_80096A24(arg0, a1);
    if (v0 < 0) {
        return v0;
    }
    if ((v0 & 0xF0) == 0) {
        return -9;
    }
    if ((D_800C3A14 = (v0 & 0xF) * 2) == 0) {
        D_800C3A14 = 0x20;
    }
    return 0;
}
