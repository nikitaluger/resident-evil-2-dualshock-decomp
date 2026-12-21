typedef struct {
    u8 b[4];
} DsPosition;

extern s32 gDsReadBlockSize;
extern s32 gDsReadPtr;
extern s32 gDsReadBlockCount;
extern s32 gDsReadMode;
extern s32 gDsReadSyncCallbackPrev;
extern s32 gDsReadStartTick;
extern s32 gDsReadBusy;

extern void (*dsReadCompleteCallback)(void);
extern void (*dsReadSyncCallback)(void);

void *dsGetPosition(s32 arg0);
s32 DsQueueCommandForPos(s32 arg0, DsPosition *arg1, s32 arg2, void *arg3, s32 arg4);
s32 vsyncService(s32 arg0);
s32 dsSetIntrCallback(void *arg0);

/**
 * Starts a CD data read of blockCount blocks from the current disc position into
 * destPtr: fills the read-engine globals, queues the read command with its
 * completion callback, records the start tick and arms the mode-1 post-read
 * cleanup. Returns 0 when a read is already in progress.
 */
s32 dsStartRead(void *pPosition, s32 blockCount, s32 destPtr, s32 command) {
    DsPosition position;
    s32 result;

    if (gDsReadBusy == 1) {
        return 0;
    }
    gDsReadBlockSize = 0x200;
    gDsReadPtr = destPtr;
    gDsReadBlockCount = blockCount;
    if (pPosition == NULL) {
        position = *(DsPosition *)dsGetPosition(0);
        command |= 0x20;
    } else {
        position = *(DsPosition *)pPosition;
        command |= 0x20;
    }
    result = DsQueueCommandForPos(command & 0xFF, &position, 6, &dsReadCompleteCallback, -1);
    gDsReadStartTick = vsyncService(-1);
    if (gDsReadMode & 1) {
        gDsReadSyncCallbackPrev = dsSetIntrCallback(&dsReadSyncCallback);
    }
    gDsReadBusy = 1;
    return result;
}
