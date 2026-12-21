extern u8 gGpuScreenInfo;
extern u8 gDebugPrintLevel[];
extern u8 gGpuReverseMode;
extern s32 gSetGraphDebugFmt;
extern void (*gGpuPrintf)(s32 *, s32, u8, u8);

/**
 * Sets the GPU debug print level (stored as a byte in gDebugPrintLevel) and, when the level is
 * non-zero, prints the SetGraphDebug banner with the level, screen type and reverse mode. Returns the
 * previous level.
 */
s32 setGraphDebug(s32 newLevel) {
    s32 oldLevel = gDebugPrintLevel[0];
    s32 level = newLevel & 0xFF;

    gDebugPrintLevel[0] = newLevel;
    if (level != 0) {
        gGpuPrintf(&gSetGraphDebugFmt, level, gGpuScreenInfo, gGpuReverseMode);
    }
    return oldLevel;
}
