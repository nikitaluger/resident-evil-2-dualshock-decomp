/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSpuTransferBusy;

/**
 * Returns nonzero when the SPU DMA transfer is idle (not busy), or zero while a transfer is still in
 * progress. Used to gate SPU/VAB operations that must wait for the previous transfer to finish.
 */
s32 spuIsTransferCompleted(void) {
    return gSpuTransferBusy != 1;
}
