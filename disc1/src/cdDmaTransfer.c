extern u8 *gCdReg0;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern s32 *gCdDmaCtrlRegPtr;
extern s32 *gDmaDpcr;
extern s32 *gDma3Madr;
extern s32 *gDma3Bcr;
extern s32 *gCdRegTable;

/**
 * Starts a CD-ROM DMA3 transfer to the given memory address and block-control value, then waits for
 * the DMA request to complete.
 */
s32 cdDmaTransfer(s32 madr, s32 bcr) {
    u8 *p;
    s32 *p2;

    *gCdReg0 = 0;
    *gCdReg3 = 0x80;
    *gCdDmaCtrlRegPtr = 0x20943;
    *gComDelay = 0x1323;
    *gDmaDpcr |= 0x8000;
    *gDma3Madr = madr;
    *gDma3Bcr = bcr | 0x10000;
    do {
    } while ((*(volatile u8 *)gCdReg0 & 0x40) == 0);
    *gCdRegTable = 0x11000000;
    while (*(volatile s32 *)gCdRegTable & 0x01000000) {
    }
    *gComDelay = 0x1325;
    return 0;
}
