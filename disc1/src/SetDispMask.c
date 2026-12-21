extern u8 dispMaskFmt[];
extern u8 gDebugPrintLevel[];
extern u8 *pGpuJumpTable;
extern s32 (*gGpuPrintf)(u8 *, s32);
void fillBytes(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Enables or disables the GPU display (`mask` != 0 enables it) by issuing the
 * GP1 display-enable command through the GPU jump table; clears a debug buffer
 * when disabling. Prints the mask when the debug print level is at least 2.
 */
void SetDispMask(s32 mask) {
    register u8 *pDebug = gDebugPrintLevel;
    u8 *pClear;
    s32 gpuCmd;

    if (*pDebug >= 2) {
        gGpuPrintf(dispMaskFmt, mask);
    }
    pClear = pDebug + 0x6A;
    if (mask == 0) {
        fillBytes(pClear, -1, 0x14);
    }
    register u8 *pJumpTbl = pGpuJumpTable;
    gpuCmd = 0x03000001;
    if (mask != 0) {
        gpuCmd = 0x03000000;
    }
    (*(void (**)(s32))(pJumpTbl + 0x10))(gpuCmd);
}
