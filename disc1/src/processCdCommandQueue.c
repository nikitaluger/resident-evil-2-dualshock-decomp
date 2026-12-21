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
extern s32 D_800B2708[];
extern void (*gDrawSyncCallback)(void);
extern volatile s32 D_800B27F4;
extern volatile s32 D_800B27F8;
extern volatile s32 D_800B27FC;
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueB;
extern s32 D_800B2810;
extern volatile CdlCmd D_800E8998[];

/**
 * Processes queued CD commands from a ring buffer, dispatching callbacks while hardware is ready and
 * returning the remaining queue count.
 */
s32 processCdCommandQueue(void) {
    volatile s32 *statusReg;

    if (*gDma2ChcrReg & 0x01000000) {
        return 1;
    }
    D_800B2810 = setIntMask(0);
    if ((gGpuTimeoutQueueA != gGpuTimeoutQueueB) && !(*gDma2ChcrReg & 0x01000000)) {
        statusReg = &D_800B27F4;
        do {
            if ((((gGpuTimeoutQueueB + 1) & 0x3F) == gGpuTimeoutQueueA) && (gDrawSyncCallback == NULL)) {
                spuInstallDmaCallback(2, 0);
            }
            while (!(*gGpuStatusReg & 0x04000000)) {
            }
            D_800E8998[gGpuTimeoutQueueB].fn(D_800E8998[gGpuTimeoutQueueB].a1, D_800E8998[gGpuTimeoutQueueB].a2);
            *statusReg = (s32)D_800E8998[gGpuTimeoutQueueB].fn;
            D_800B27F8 = D_800E8998[gGpuTimeoutQueueB].a1;
            D_800B27FC = D_800E8998[gGpuTimeoutQueueB].a2;
            gGpuTimeoutQueueB = (gGpuTimeoutQueueB + 1) & 0x3F;
        } while ((gGpuTimeoutQueueA != gGpuTimeoutQueueB) && !(*gDma2ChcrReg & 0x01000000));
    }
    setIntMask(D_800B2810);
    if ((gGpuTimeoutQueueA == gGpuTimeoutQueueB) && !(*gDma2ChcrReg & 0x01000000) && (D_800B2708[0] != 0) && (gDrawSyncCallback != NULL)) {
        volatile s32 *pendingFlag;

        pendingFlag = &D_800B2708[0];
        *pendingFlag = 0;
        gDrawSyncCallback();
    }
    return (gGpuTimeoutQueueA - gGpuTimeoutQueueB) & 0x3F;
}
