extern u8 gGpuScreenInfo;
extern u8 D_800B2702[];
extern u8 D_800B2703;
extern s32 D_8001250C;
extern void (*D_800B26FC)(s32 *, s32, u8, u8);

s32 func_80090178(s32 arg0) {
    s32 old = D_800B2702[0];
    s32 level = arg0 & 0xFF;

    D_800B2702[0] = arg0;
    if (level != 0) {
        D_800B26FC(&D_8001250C, level, gGpuScreenInfo, D_800B2703);
    }
    return old;
}
