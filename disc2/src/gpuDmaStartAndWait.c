/* identical to func_80091B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *g_gpuDmaAddrReg;
extern s32 *g_gpuDmaLenReg;
extern volatile s32 *g_gpuDmaCtrlReg;
extern s32 *g_dmaDpcrReg;
void beginGpuTimeout(void);
s32 checkGpuTimeoutExpired(void);

/* Starts a GPU DMA transfer from baseAddr + slot*4 - 4 with length slot, enables DMA channel 2, then polls the DMA control register until the transfer completes or the GPU timeout expires; returns the slot on success or -1 on timeout. */ s32 gpuDmaStartAndWait(s32 baseAddr, s32 slot) {
    s32 offset;

    *g_dmaDpcrReg |= 0x08000000;
    *g_gpuDmaCtrlReg = 0;
    offset = (slot * 4) - 4;
    *g_gpuDmaAddrReg = baseAddr + offset;
    *g_gpuDmaLenReg = slot;
    *g_gpuDmaCtrlReg = 0x11000002;
    beginGpuTimeout();
    if (*g_gpuDmaCtrlReg & 0x01000000) {
        do {
            if (checkGpuTimeoutExpired() != 0) {
                return -1;
            }
        } while (*g_gpuDmaCtrlReg & 0x01000000);
    }
    return slot;
}
