/* identical to func_80090304 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 s_setDispMaskFmt[];
extern u8 gDebugLevel[];
extern u8 *gGpuJumpTable;
extern s32 (*g_gpuDebugPrintf)(u8 *, s32);
void memset(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Sets the GPU display mask (0 = masked/off, nonzero = unmasked/on).
 * Logs the call at debug level >= 2 and clears the mask-rect area when masking.
 */
void setDisplayMask(s32 enable) {
    register u8 *p = gDebugLevel;
    u8 *maskRect;
    s32 mode;

    if (*p >= 2) {
        g_gpuDebugPrintf(s_setDispMaskFmt, enable);
    }
    maskRect = p + 0x6A;
    if (enable == 0) {
        memset(maskRect, -1, 0x14);
    }
    register u8 *fp = gGpuJumpTable;
    mode = 0x03000001;
    if (enable != 0) {
        mode = 0x03000000;
    }
    (*(void (**)(s32))(fp + 0x10))(mode);
}
