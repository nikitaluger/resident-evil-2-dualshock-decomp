extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2ChcrReg;
extern s32 gGpuTimeoutQueueA;
extern s32 gGpuTimeoutQueueReadIndex;
void gpuResetTimeout(void);
s32 processCdCommandQueue(void);
s32 gpuCheckTimeout(void);

/**
 * Synchronises with the GPU. In blocking mode (mode 0) it services queued commands and waits until the
 * command queue is empty and the GPU DMA channel and renderer are idle, returning 0, or -1 if the GPU
 * times out. In non-blocking mode it services the queue once and returns the number of commands still
 * pending (1 when the GPU is busy with nothing queued).
 */
s32 gpuSync(s32 mode) {
    s32 pending;
    s32 timeout;

    if (mode == 0) {
        gpuResetTimeout();
        goto loop_3_test;
loop_3:
        processCdCommandQueue();
        timeout = -1;
        if (gpuCheckTimeout() != 0) {
            return timeout;
        }
loop_3_test:
        if (gGpuTimeoutQueueA != gGpuTimeoutQueueReadIndex) {
            goto loop_3;
        }
        goto loop_6_test;
loop_6:
        timeout = -1;
        if (gpuCheckTimeout() != 0) {
            return timeout;
        }
loop_6_test:
        if (!(*gDma2ChcrReg & 0x01000000) && (*gGpuStatusReg & 0x04000000)) {
            return 0;
        }
        goto loop_6;
    }
    pending = (gGpuTimeoutQueueA - gGpuTimeoutQueueReadIndex) & 0x3F;
    if (pending != 0) {
        processCdCommandQueue();
    }
    if ((*gDma2ChcrReg & 0x01000000) || !(*gGpuStatusReg & 0x04000000)) {
        if (pending == 0) {
            return 1;
        }
        return pending;
    }
    return pending;
}
