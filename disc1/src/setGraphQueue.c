extern s32 gSetGrapQueFmt;
extern void *pGpuJumpTable;
extern void (*gGpuPrintf)(s32 *fmt, s32 value);
extern u8 gGrapQue[];
extern u8 gDebugPrintLevel;
void spuInstallDmaCallback(s32 arg0, s32 arg1);

/**
 * Sets the current GPU graph-queue mode. When the mode changes it notifies the
 * GPU jump table, stores the new mode and runs the GPU sync callback; it returns
 * the previous mode (printing the new one when the debug level is high enough).
 */
u8 setGraphQueue(s32 queue) {
    u8 oldQueue;

    oldQueue = gGrapQue[0];
    if (gDebugPrintLevel >= 2) {
        gGpuPrintf(&gSetGrapQueFmt, queue);
    }
    if (queue != gGrapQue[0]) {
        (*(void (**)(s32))((u8 *)pGpuJumpTable + 0x34))(1);
        gGrapQue[0] = queue;
        spuInstallDmaCallback(2, 0);
    }
    return oldQueue;
}
