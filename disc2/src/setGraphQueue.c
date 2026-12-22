/* identical to func_800901DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSetGraphQueueFmt;
extern void *gGpuJumpTable;
extern void (*g_gpuDebugPrintf)(s32 *arg0, s32 arg1);
extern u8 gGraphQueueMode[];
extern u8 gDebugLevel;
void callDmaCallback(s32 arg0, s32 arg1);

/**
 * Sets the graphics queue mode and returns the previous mode.
 *
 * When debug level is 2 or higher it prints the requested mode. If the mode
 * changes, it resets the GPU queue state through the GPU jump table and then
 * stores the new mode.
 */
u8 setGraphQueue(s32 mode) {
    u8 prevMode;

    prevMode = gGraphQueueMode[0];
    if (gDebugLevel >= 2) {
        g_gpuDebugPrintf(&gSetGraphQueueFmt, mode);
    }
    if (mode != gGraphQueueMode[0]) {
        (*(void (**)(s32))((u8 *)gGpuJumpTable + 0x34))(1);
        gGraphQueueMode[0] = mode;
        callDmaCallback(2, 0);
    }
    return prevMode;
}
