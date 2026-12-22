typedef struct {
    void (*fn)(s32 arg0, s32 arg1);
    s32 a1;
    s32 a2;
    u8 pad[0x54];
} CdlCmd;

void spuInstallDmaCallback(s32 arg0, s32 arg1);
s32 setIntMask(s32 arg0);

extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern s32 gCdDrawSyncPending[];
extern void (*gDrawSyncCallback)(void);
extern volatile s32 gCdCmdCallback;
extern volatile s32 gCdCmdArg1;
extern volatile s32 gCdCmdArg2;
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueReadIndex;
extern s32 gCdProcessIntMask;
extern volatile CdlCmd gCdCmdRing[];

/**
 * Processes queued CD commands from a ring buffer, dispatching callbacks while hardware is ready and
 * returning the remaining queue count.
 */
s32 processCdCommandQueue(void) {
    volatile s32 *statusReg;

    if (*gDma2ChcrReg & 0x01000000) {
        return 1;
    }
    gCdProcessIntMask = setIntMask(0);
    if ((gGpuTimeoutQueueA != gGpuTimeoutQueueReadIndex) && !(*gDma2ChcrReg & 0x01000000)) {
        statusReg = &gCdCmdCallback;
        do {
            if ((((gGpuTimeoutQueueReadIndex + 1) & 0x3F) == gGpuTimeoutQueueA) && (gDrawSyncCallback == NULL)) {
                spuInstallDmaCallback(2, 0);
            }
            while (!(*gGpuStatusReg & 0x04000000)) {
            }
            gCdCmdRing[gGpuTimeoutQueueReadIndex].fn(gCdCmdRing[gGpuTimeoutQueueReadIndex].a1, gCdCmdRing[gGpuTimeoutQueueReadIndex].a2);
            *statusReg = (s32)gCdCmdRing[gGpuTimeoutQueueReadIndex].fn;
            gCdCmdArg1 = gCdCmdRing[gGpuTimeoutQueueReadIndex].a1;
            gCdCmdArg2 = gCdCmdRing[gGpuTimeoutQueueReadIndex].a2;
            gGpuTimeoutQueueReadIndex = (gGpuTimeoutQueueReadIndex + 1) & 0x3F;
        } while ((gGpuTimeoutQueueA != gGpuTimeoutQueueReadIndex) && !(*gDma2ChcrReg & 0x01000000));
    }
    setIntMask(gCdProcessIntMask);
    if ((gGpuTimeoutQueueA == gGpuTimeoutQueueReadIndex) && !(*gDma2ChcrReg & 0x01000000) && (gCdDrawSyncPending[0] != 0) && (gDrawSyncCallback != NULL)) {
        volatile s32 *pendingFlag;

        pendingFlag = &gCdDrawSyncPending[0];
        *pendingFlag = 0;
        gDrawSyncCallback();
    }
    return (gGpuTimeoutQueueA - gGpuTimeoutQueueReadIndex) & 0x3F;
}
