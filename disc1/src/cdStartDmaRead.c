extern u8 *gCdReg0;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern s32 *gCdDmaCtrlRegPtr;
extern s32 *gDmaDpcr;
extern s32 *gDma3Madr;
extern s32 *gDma3Bcr;
extern s32 *gCdRegTable;

/**
 * Configures the CDROM and DMA channel 3 registers for a CD data read into the
 * given memory address/size, waits for the CD data-request bit, then triggers
 * the DMA transfer.
 */
s32 cdStartDmaRead(s32 arg0, s32 arg1) {
    volatile s32 sp0;

    *gCdReg0 = 0;
    *gCdReg3 = 0x80;
    *gCdDmaCtrlRegPtr = 0x21020843;
    *gComDelay = 0x1325;
    *gDmaDpcr |= 0x8000;
    *gDma3Madr = arg0;
    *gDma3Bcr = arg1 | 0x10000;
    while ((*(volatile u8 *)gCdReg0 & 0x40) == 0) {
    }
    *gCdRegTable = 0x11400100;
    sp0 = *gCdRegTable;
    return 0;
}
