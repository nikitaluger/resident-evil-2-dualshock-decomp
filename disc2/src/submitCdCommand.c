typedef struct {
    void (*callback)(s32 *data, s32 param);
    s32 *arg;
    s32 arg2;
    s32 payload[21];
} CdlCmd;

void callDmaCallback(s32 arg0, s32 arg1);
s32 setIntMask(s32 arg0);
s32 flushCdQueue(void);
void beginGpuTimeout(void);
s32 checkGpuTimeoutExpired(void);

extern u8 gGraphQueueMode;
extern s32 cmdPending;
extern s32 gDrawSyncCallback;
extern volatile s32 *gpuControlPort;
extern volatile s32 *gDma2Chcr;
extern volatile s32 activeCmd[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 cdSavedState;
extern volatile s32 gCdCmdWriteIdx;
extern volatile s32 gCdCmdReadIdx;
extern volatile CdlCmd cdCmdQueue[];

/**
 * Submits a command (callback plus arguments) to the 64-entry CD/DMA command ring.
 * If the queue is empty and the DMA channel is idle the callback runs immediately;
 * otherwise the command is copied into the ring, with a stack copy of up to size
 * bytes of payload data, and the queue is flushed. Returns -1 if the queue is
 * stuck, 0 for an immediate run, or the number of queued commands.
 */
s32 submitCdCommand(void (*callback)(s32 *data, s32 param), s32 *data, s32 size, s32 param) {
    s32 *p;
    s32 index;

    beginGpuTimeout();
    while (((gCdCmdWriteIdx + 1) & 0x3F) == gCdCmdReadIdx) {
        if (checkGpuTimeoutExpired() != 0) {
            return -1;
        }
        flushCdQueue();
    }
    cdSavedState.value = setIntMask(0);
    cmdPending = 1;
    if ((gGraphQueueMode == 0) || ((gCdCmdWriteIdx == gCdCmdReadIdx) && !(*gDma2Chcr & 0x01000000) && (gDrawSyncCallback == 0))) {
        while (!(*gpuControlPort & 0x04000000)) {
        }
        callback(data, param);
        activeCmd[0] = (s32)callback;
        activeCmd[1] = (s32)data;
        activeCmd[2] = param;
        setIntMask(cdSavedState.value);
        return 0;
    }
    callDmaCallback(2, (s32)flushCdQueue);
    if (size != 0) {
        for (index = 0; index < size / 4; index++) {
            cdCmdQueue[gCdCmdWriteIdx].payload[index] = data[index];
        }
        cdCmdQueue[gCdCmdWriteIdx].arg = cdCmdQueue[gCdCmdWriteIdx].payload;
    } else {
        cdCmdQueue[gCdCmdWriteIdx].arg = data;
    }
    cdCmdQueue[gCdCmdWriteIdx].arg2 = param;
    cdCmdQueue[gCdCmdWriteIdx].callback = callback;
    gCdCmdWriteIdx = (gCdCmdWriteIdx + 1) & 0x3F;
    setIntMask(cdSavedState.value);
    flushCdQueue();
    return (gCdCmdWriteIdx - gCdCmdReadIdx) & 0x3F;
}
