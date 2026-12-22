extern volatile s32 *gDmaIntCtrl;
extern s32 dmaCallbackTable[8];
extern void InterruptCallback(s32, void *);
extern void clearWords(s32 *, s32);
extern s32 setDmaCallback(s32, s32);
extern void handleDmaInterrupt(void);

/**
 * Initialises DMA interrupt handling: clears the eight DMA callback slots,
 * clears the DMA interrupt control register, installs handleDmaInterrupt for
 * interrupt 3, and returns setDmaCallback, the per-channel installer.
 */
void *initDmaInterrupt(void) {
    clearWords(dmaCallbackTable, 8);
    *gDmaIntCtrl = 0;
    InterruptCallback(3, handleDmaInterrupt);
    return setDmaCallback;
}
