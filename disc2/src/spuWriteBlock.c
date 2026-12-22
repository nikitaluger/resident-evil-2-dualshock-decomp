/* identical to func_80085B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 spuDoDmaTransfer();
extern s32 gSpuTransferBusy;
extern s32 gSpuDmaCallbackAddr;

/**
 * Writes a block of main-RAM data to SPU memory at the transfer address already set by spuSetSpuAddr,
 * clamping the size to the largest single DMA transfer (0x7EFF0) and clearing the transfer-busy flag
 * when no DMA callback is installed. Returns the clamped size actually sent.
 */
u32 spuWriteBlock(s32 srcAddr, u32 size) {
    u32 clampedSize;

    clampedSize = size;
    if (clampedSize > 0x7EFF0U) {
        clampedSize = 0x7EFF0;
    }
    spuDoDmaTransfer(srcAddr, clampedSize);
    if (gSpuDmaCallbackAddr == 0) {
        gSpuTransferBusy = 0;
    }
    return clampedSize;
}
