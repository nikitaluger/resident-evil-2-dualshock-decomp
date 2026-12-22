s32 vblankTimer(s32 arg0);
void biosPrintf();
s32 vblankTimer(s32);
s32 setIntMask(s32);
extern s32 gpuTimeoutMsg;
extern s32 gpuFuncMsg;
extern volatile s32 *gpuControlPort;
extern volatile s32 *dma2Madr;
extern volatile s32 *gDma2Chcr;
extern volatile s32 *g_dmaDpcrReg;
extern volatile s32 activeCmd[];
extern volatile s32 gCdCmdWriteIdx;
extern volatile s32 gCdCmdReadIdx;
extern s32 savedIntMask;
extern volatile s32 gpuTimeoutDeadline;
extern volatile s32 gpuTimeoutCount;

/**
 * Checks whether the GPU/CD operation in progress has timed out, either because the deadline set by
 * beginGpuTimeout has passed or because it has been polled too many times. On timeout it dumps GPU,
 * DMA and CD-command-queue state, resets the GPU and DMA2, restores the interrupt mask and returns -1;
 * otherwise it returns 0 so the caller keeps waiting.
 */
s32 checkGpuTimeoutExpired(void) {
    s32 gpuStat;
    s32 writeIdx;
    s32 readIdx;
    s32 dmaAddr;
    s32 intMask;

    if ((gpuTimeoutDeadline < vblankTimer(-1)) || (gpuTimeoutCount++ > GPU_TIMEOUT_SPIN_MAX)) {
        gpuStat = *gpuControlPort;
        writeIdx = gCdCmdWriteIdx;
        readIdx = gCdCmdReadIdx;
        dmaAddr = *dma2Madr;
        biosPrintf(&gpuTimeoutMsg, (writeIdx - readIdx) & CD_CMD_QUEUE_MASK, *gpuControlPort, *gDma2Chcr, dmaAddr);
        biosPrintf(&gpuFuncMsg, activeCmd[0], activeCmd[1], activeCmd[2]);
        intMask = setIntMask(0);
        gCdCmdReadIdx = 0;
        gCdCmdWriteIdx = gCdCmdReadIdx;
        savedIntMask = intMask;
        *gDma2Chcr = 0x401;
        *g_dmaDpcrReg |= DMA_DPCR_DMA2_ENABLE;
        *gpuControlPort = 0x02000000;
        *gpuControlPort = 0x01000000;
        setIntMask(savedIntMask);
        return -1;
    }
    return 0;
}
