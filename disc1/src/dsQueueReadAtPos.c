extern s32 gCdSectorMode;
void cdDataReadyCallback(void);
void StCdInterruptHook(void);
void *dsSetIntrCallback(void *arg0);
void *setDsEventHook(void *arg0);
s32 DsQueueCommandForPos(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/**
 * Queues a CD ReadS command for a disc position, optionally switching the CD data-ready interrupt
 * handlers while the command is queued. Returns 0 on success or the queue's error code.
 */
s32 dsQueueReadAtPos(s32 arg0, s32 arg1) {
    s32 result;
    void *oldIntrCallback;
    void *oldEventHook;

    if (arg1 & 0x100) {
        if (arg1 & 0x20) {
            gCdSectorMode = 0;
        } else {
            gCdSectorMode = 1;
        }
        oldIntrCallback = dsSetIntrCallback((void *)cdDataReadyCallback);
        oldEventHook = setDsEventHook((void *)StCdInterruptHook);
        result = DsQueueCommandForPos(arg1 & 0xFF, arg0, 0x1B, 0, -1);
        if (result == 0) {
            dsSetIntrCallback(oldIntrCallback);
            setDsEventHook(oldEventHook);
            return 0;
        }
        return result;
    }
    return DsQueueCommandForPos(arg1 & 0xFF, arg0, 0x1B, 0, -1);
}
