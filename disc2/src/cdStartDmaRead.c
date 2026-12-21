extern u8 *gCdStatusReg;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern s32 *gCdromDelay;
extern s32 *gDmaDpcr;
extern s32 *gCdDmaMadr;
extern s32 *gCdDmaBcr;
extern s32 *gCdDmaChcr;

/**
 * Starts a CD-ROM DMA read: programs the CD-ROM timing values, enables the DMA channel, points
 * DMA3 at dst for wordCount words, waits until the CD data FIFO has data, then starts the
 * transfer and latches the channel control value. Returns 0.
 */
s32 cdStartDmaRead(s32 dst, s32 wordCount) {
    volatile s32 sp0;

    *gCdStatusReg = 0;
    *gCdReg3 = 0x80;
    *gCdromDelay = 0x21020843;
    *gComDelay = 0x1325;
    *gDmaDpcr |= 0x8000;
    *gCdDmaMadr = dst;
    *gCdDmaBcr = wordCount | 0x10000;
    while ((*(volatile u8 *)gCdStatusReg & 0x40) == 0) {
    }
    *gCdDmaChcr = 0x11400100;
    sp0 = *gCdDmaChcr;
    return 0;
}
