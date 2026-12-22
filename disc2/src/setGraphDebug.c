/* identical to func_80090178 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gGpuEnv;
extern u8 gDebugLevel[];
extern u8 gGpuDebugReverse;
extern s32 s_setGraphDebugFmt;
extern void (*g_gpuDebugPrintf)(s32 *, s32, u8, u8);

/**
 * Sets the graphics debug level, prints the new level/type/reverse settings when non-zero, and returns
 * the previous level.
 */
s32 setGraphDebug(s32 newLevel) {
    s32 prevLevel = gDebugLevel[0];
    s32 level = newLevel & 0xFF;

    gDebugLevel[0] = newLevel;
    if (level != 0) {
        g_gpuDebugPrintf(&s_setGraphDebugFmt, level, gGpuEnv, gGpuDebugReverse);
    }
    return prevLevel;
}
