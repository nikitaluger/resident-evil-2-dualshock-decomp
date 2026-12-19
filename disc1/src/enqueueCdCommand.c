typedef struct {
    void (*fn)(s32 *arg0, s32 arg1);
    s32 *a1;
    s32 a2;
    s32 data[21];
} CdlCmd8009245C;

void func_800860E4(s32 arg0, s32 arg1);
s32 func_80086200(s32 arg0);
s32 processCdCommandQueue(void);
void gpuResetTimeout(void);
s32 gpuCheckTimeout(void);

extern u8 D_800B2701;
extern s32 D_800B2708;
extern s32 D_800B270C;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 D_800B27F4[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 D_800B280C;
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueB;
extern volatile CdlCmd8009245C D_800E8998[];

/**
 * Enqueues a CD command callback/args into the 64-entry command ring, or issues it immediately
 * when the queue is idle and the CD subsystem is ready. Returns 0 for immediate dispatch, queued
 * entry count on success, or -1 when the queue cannot make progress.
 */
s32 enqueueCdCommand(void (*callback)(s32 *arg1, s32 arg3), s32 *args, s32 argSize, s32 param) {
    s32 *p;
    s32 i;

    gpuResetTimeout();
    while (((gGpuTimeoutQueueA + 1) & 0x3F) == gGpuTimeoutQueueB) {
        if (gpuCheckTimeout() != 0) {
            return -1;
        }
        processCdCommandQueue();
    }
    D_800B280C.value = func_80086200(0);
    D_800B2708 = 1;
    if ((D_800B2701 == 0) || ((gGpuTimeoutQueueA == gGpuTimeoutQueueB) && !(*gDma2ChcrReg & 0x01000000) && (D_800B270C == 0))) {
        while (!(*gGpuStatusReg & 0x04000000)) {
        }
        callback(args, param);
        D_800B27F4[0] = (s32)callback;
        D_800B27F4[1] = (s32)args;
        D_800B27F4[2] = param;
        func_80086200(D_800B280C.value);
        return 0;
    }
    func_800860E4(2, (s32)processCdCommandQueue);
    if (argSize != 0) {
        for (i = 0; i < argSize / 4; i++) {
            D_800E8998[gGpuTimeoutQueueA].data[i] = args[i];
        }
        D_800E8998[gGpuTimeoutQueueA].a1 = D_800E8998[gGpuTimeoutQueueA].data;
    } else {
        D_800E8998[gGpuTimeoutQueueA].a1 = args;
    }
    D_800E8998[gGpuTimeoutQueueA].a2 = param;
    D_800E8998[gGpuTimeoutQueueA].fn = callback;
    gGpuTimeoutQueueA = (gGpuTimeoutQueueA + 1) & 0x3F;
    func_80086200(D_800B280C.value);
    processCdCommandQueue();
    return (gGpuTimeoutQueueA - gGpuTimeoutQueueB) & 0x3F;
}
