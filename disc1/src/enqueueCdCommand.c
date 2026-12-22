typedef struct {
    void (*fn)(s32 *arg0, s32 arg1);
    s32 *a1;
    s32 a2;
    s32 data[21];
} CdlCmd8009245C;

void spuInstallDmaCallback(s32 arg0, s32 arg1);
s32 setIntMask(s32 arg0);
s32 processCdCommandQueue(void);
void gpuResetTimeout(void);
s32 gpuCheckTimeout(void);

extern u8 gGrapQue;
extern s32 gCdDrawSyncPending;
extern s32 gDrawSyncCallback;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 gCdCmdCallback[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gCdSavedIntMask;
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueReadIndex;
extern volatile CdlCmd8009245C gCdCmdRing[];

/**
 * Enqueues a CD command callback/args into the 64-entry command ring, or issues it immediately
 * when the queue is idle and the CD subsystem is ready. Returns 0 for immediate dispatch, queued
 * entry count on success, or -1 when the queue cannot make progress.
 */
s32 enqueueCdCommand(void (*callback)(s32 *arg1, s32 arg3), s32 *args, s32 argSize, s32 param) {
    s32 *p;
    s32 i;

    gpuResetTimeout();
    while (((gGpuTimeoutQueueA + 1) & 0x3F) == gGpuTimeoutQueueReadIndex) {
        if (gpuCheckTimeout() != 0) {
            return -1;
        }
        processCdCommandQueue();
    }
    gCdSavedIntMask.value = setIntMask(0);
    gCdDrawSyncPending = 1;
    if ((gGrapQue == 0) || ((gGpuTimeoutQueueA == gGpuTimeoutQueueReadIndex) && !(*gDma2ChcrReg & 0x01000000) && (gDrawSyncCallback == 0))) {
        while (!(*gGpuStatusReg & 0x04000000)) {
        }
        callback(args, param);
        gCdCmdCallback[0] = (s32)callback;
        gCdCmdCallback[1] = (s32)args;
        gCdCmdCallback[2] = param;
        setIntMask(gCdSavedIntMask.value);
        return 0;
    }
    spuInstallDmaCallback(2, (s32)processCdCommandQueue);
    if (argSize != 0) {
        for (i = 0; i < argSize / 4; i++) {
            gCdCmdRing[gGpuTimeoutQueueA].data[i] = args[i];
        }
        gCdCmdRing[gGpuTimeoutQueueA].a1 = gCdCmdRing[gGpuTimeoutQueueA].data;
    } else {
        gCdCmdRing[gGpuTimeoutQueueA].a1 = args;
    }
    gCdCmdRing[gGpuTimeoutQueueA].a2 = param;
    gCdCmdRing[gGpuTimeoutQueueA].fn = callback;
    gGpuTimeoutQueueA = (gGpuTimeoutQueueA + 1) & 0x3F;
    setIntMask(gCdSavedIntMask.value);
    processCdCommandQueue();
    return (gGpuTimeoutQueueA - gGpuTimeoutQueueReadIndex) & 0x3F;
}
