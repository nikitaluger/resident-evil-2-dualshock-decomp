extern volatile s32 *pDmaIrqControl;
extern s32 dmaChannelHandlers;
extern void InterruptCallback(s32, void *);
extern void zeroWords(s32 *, s32);
extern void dmaSetChannelHandler(void);
extern void dmaInterruptHandler(void);

/**
 * Initializes DMA interrupt handling: clears the eight DMA channel handler
 * slots, disables the DMA interrupt control register, hooks dmaInterruptHandler
 * for interrupt 3, and returns the channel handler installer.
 */
void *initDmaInterrupt(void) {
    zeroWords(&dmaChannelHandlers, 8);
    *pDmaIrqControl = 0;
    InterruptCallback(3, dmaInterruptHandler);
    return dmaSetChannelHandler;
}
