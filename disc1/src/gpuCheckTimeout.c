void biosA0Printf();
s32 vsyncService(s32);
s32 setIntMask(s32);
extern s32 D_80012674;
extern s32 D_800126A8;
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2MadrReg;
extern volatile s32 *gDma2ChcrReg;
extern volatile s32 *gDmaDpcrReg;
extern volatile s32 D_800B27F4[];
extern volatile s32 gGpuTimeoutQueueA;
extern volatile s32 gGpuTimeoutQueueB;
extern s32 gGpuSavedIntMask;
extern volatile s32 gGpuTimeoutDeadline;
extern volatile s32 gGpuTimeoutCount;

/**
 * Checks the GPU/DMA timeout: when the deadline passes or the retry count runs out it dumps the GPU
 * status, DMA address and queue state through the BIOS printf, then resets the DMA/GPU registers and
 * restores the interrupt mask. Returns -1 on timeout, 0 otherwise.
 */
s32 gpuCheckTimeout(void) {
    s32 stat;
    s32 queueA;
    s32 queueB;
    s32 dmaAddress;
    s32 savedMask;

    if ((gGpuTimeoutDeadline < vsyncService(-1)) || (gGpuTimeoutCount++ > 0xF0000)) {
        stat = *gGpuStatusReg;
        queueA = gGpuTimeoutQueueA;
        queueB = gGpuTimeoutQueueB;
        dmaAddress = *gDma2MadrReg;
        biosA0Printf(&D_80012674, (queueA - queueB) & 0x3F, *gGpuStatusReg, *gDma2ChcrReg, dmaAddress);
        biosA0Printf(&D_800126A8, D_800B27F4[0], D_800B27F4[1], D_800B27F4[2]);
        savedMask = setIntMask(0);
        gGpuTimeoutQueueB = 0;
        gGpuTimeoutQueueA = gGpuTimeoutQueueB;
        gGpuSavedIntMask = savedMask;
        *gDma2ChcrReg = 0x401;
        *gDmaDpcrReg |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        setIntMask(gGpuSavedIntMask);
        return -1;
    }
    return 0;
}
