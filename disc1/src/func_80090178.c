extern u8 gGpuScreenInfo;
extern u8 gDebugPrintLevel[];
extern u8 gGpuReverseMode;
extern s32 D_8001250C;
extern void (*gGpuPrintf)(s32 *, s32, u8, u8);

s32 func_80090178(s32 arg0) {
    s32 old = gDebugPrintLevel[0];
    s32 level = arg0 & 0xFF;

    gDebugPrintLevel[0] = arg0;
    if (level != 0) {
        gGpuPrintf(&D_8001250C, level, gGpuScreenInfo, gGpuReverseMode);
    }
    return old;
}
