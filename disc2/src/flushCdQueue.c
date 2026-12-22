/* identical to func_8009273C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    void (*fn)(s32 arg0, s32 arg1);
    s32 a1;
    s32 a2;
    u8 pad[0x54];
} CdlCmd;

void callDmaCallback(s32 arg0, s32 arg1);
s32 setIntMask(s32 arg0);

extern volatile s32 *gpuControlPort;
extern volatile s32 *gDma2Chcr;
extern s32 cmdPending[];
extern void (*gDrawSyncCallback)(void);
extern volatile s32 activeCmd;
extern volatile s32 activeCmdArg;
extern volatile s32 activeCmdParam;
extern volatile s32 gCdCmdWriteIdx;
extern volatile s32 gCdCmdReadIdx;
extern s32 cdFlushSavedIntMask;
extern volatile CdlCmd cdCmdQueue[];

/**
 * Drains the queued CD commands when the CD hardware is ready, dispatching each callback in FIFO order
 * and returning the remaining queue count.
 */
s32 flushCdQueue(void) {
    volatile s32 *queueState;

    if (*gDma2Chcr & 0x01000000) {
        return 1;
    }
    cdFlushSavedIntMask = setIntMask(0);
    if ((gCdCmdWriteIdx != gCdCmdReadIdx) && !(*gDma2Chcr & 0x01000000)) {
        queueState = &activeCmd;
        do {
            if ((((gCdCmdReadIdx + 1) & 0x3F) == gCdCmdWriteIdx) && (gDrawSyncCallback == NULL)) {
                callDmaCallback(2, 0);
            }
            while (!(*gpuControlPort & 0x04000000)) {
            }
            cdCmdQueue[gCdCmdReadIdx].fn(cdCmdQueue[gCdCmdReadIdx].a1, cdCmdQueue[gCdCmdReadIdx].a2);
            *queueState = (s32)cdCmdQueue[gCdCmdReadIdx].fn;
            activeCmdArg = cdCmdQueue[gCdCmdReadIdx].a1;
            activeCmdParam = cdCmdQueue[gCdCmdReadIdx].a2;
            gCdCmdReadIdx = (gCdCmdReadIdx + 1) & 0x3F;
        } while ((gCdCmdWriteIdx != gCdCmdReadIdx) && !(*gDma2Chcr & 0x01000000));
    }
    setIntMask(cdFlushSavedIntMask);
    if ((gCdCmdWriteIdx == gCdCmdReadIdx) && !(*gDma2Chcr & 0x01000000) && (cmdPending[0] != 0) && (gDrawSyncCallback != NULL)) {
        volatile s32 *pendingFlag;

        pendingFlag = &cmdPending[0];
        *pendingFlag = 0;
        gDrawSyncCallback();
    }
    return (gCdCmdWriteIdx - gCdCmdReadIdx) & 0x3F;
}
