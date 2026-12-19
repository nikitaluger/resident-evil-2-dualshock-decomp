extern s32 D_800125E4;
extern void (*gGpuPrintf)(s32 *arg0, s32 *arg1, s32 arg2);
extern u8 gDebugPrintLevel;
extern s32 D_800B27BC;

s32 *func_800907F0(s32 *arg0, s32 arg1) {
    
    s32 *temp_a0;
    if (gDebugPrintLevel >= 2) {
        gGpuPrintf(&D_800125E4, arg0, arg1);
    }
    arg1 -= 1;
    if (arg1 != 0) {
        do {
            arg1 -= 1;
            temp_a0 = (s32 *)((s8 *)arg0 + 4);
            *(s8 *)((u8 *)arg0 + 3) = 0;
            { s32 old; s32 masked; masked = (s32)temp_a0 & 0xFFFFFF; old = *arg0 & 0xFF000000; old |= masked; *arg0 = old; }
            arg0 = temp_a0;
        } while (arg1 != 0);
    }
    *arg0 = (s32)&D_800B27BC & 0xFFFFFF;
    return arg0;
}
