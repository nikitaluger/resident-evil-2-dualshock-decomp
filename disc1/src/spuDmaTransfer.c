void spuSetAccessDelay(void);
void spuDelay(void);
extern u8 *spuRegs;
extern volatile s32 *pDma4Madr;
extern volatile s32 *pDma4Bcr;
extern volatile s32 *pDma4Chcr;
extern s32 gSpuDmaBusy;

/**
 * Starts a DMA transfer between main RAM and SPU memory: programs the SPU
 * transfer address and control bits, waits on the SPU, sets the SPU access
 * delay, then loads DMA channel 4 (memory address, block count and control)
 * and marks the transfer busy.
 */
void spuDmaTransfer(s32 ramAddr, s16 spuAddr, s32 blockCount) {
    *(volatile s16 *) ((u8 *) spuRegs + 0x1A6) = spuAddr;
    spuDelay();
    *(volatile u16 *) ((u8 *) spuRegs + 0x1AA) = (u16) (*(volatile u16 *) ((u8 *) spuRegs + 0x1AA) | 0x30);
    spuDelay();
    spuSetAccessDelay();
    *pDma4Madr = ramAddr;
    *pDma4Bcr = (blockCount << 0x10) | 0x10;
    gSpuDmaBusy = 1;
    *pDma4Chcr = 0x01000200;
}
