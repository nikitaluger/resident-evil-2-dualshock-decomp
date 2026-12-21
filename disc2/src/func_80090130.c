/* identical to func_80090178 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuEnv;
extern u8 gDebugLevel[];
extern u8 gGpuDebugReverse;
extern s32 D_8001250C;
extern void (*g_printf)(s32 *, s32, u8, u8);

s32 func_80090130(s32 arg0) {
    s32 old = gDebugLevel[0];
    s32 level = arg0 & 0xFF;

    gDebugLevel[0] = arg0;
    if (level != 0) {
        g_printf(&D_8001250C, level, gGpuEnv, gGpuDebugReverse);
    }
    return old;
}
