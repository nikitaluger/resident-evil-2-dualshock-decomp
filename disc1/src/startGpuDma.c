/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern volatile s32 *gGpuStatusReg;
extern volatile s32 *gDma2MadrReg;
extern volatile s32 *gDma2BcrReg;
extern volatile s32 *gDma2ChcrReg;

/**
 * Starts a DMA transfer of a GPU command packet: sets GP1 to CPU-to-GP0 DMA direction, loads the
 * packet address into DMA2's MADR, clears BCR, then kicks CHCR to begin the transfer. The GPU
 * rectangle helpers use it to submit their display lists.
 */
void startGpuDma(s32 pkt) {
    *gGpuStatusReg = 0x04000002;
    *gDma2MadrReg = pkt;
    *gDma2BcrReg = 0;
    *gDma2ChcrReg = 0x01000401;
}
