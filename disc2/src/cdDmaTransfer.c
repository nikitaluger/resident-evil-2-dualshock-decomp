/* identical to func_80088920 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gCdStatusReg;
extern u8 *gCdReg3;
extern s32 *gComDelay;
extern s32 *gCdromDelay;
extern s32 *gDmaDpcr;
extern s32 *gCdDmaMadr;
extern s32 *gCdDmaBcr;
extern s32 *gCdDmaChcr;

/**
 * Reads data from the CD-ROM data FIFO into memory over DMA3: sets the CD delays and enables the DMA
 * channel, waits for CD data, starts a one-block DMA of wordCount words to dst, waits for it to
 * finish, then restores the command delay. Returns 0.
 */
s32 cdDmaTransfer(s32 dst, s32 wordCount) {
    u8 *p;
    s32 *p2;

    *gCdStatusReg = 0;
    *gCdReg3 = 0x80;
    *gCdromDelay = 0x20943;
    *gComDelay = 0x1323;
    *gDmaDpcr |= 0x8000;
    *gCdDmaMadr = dst;
    *gCdDmaBcr = wordCount | 0x10000;
    do {
    } while ((*(volatile u8 *)gCdStatusReg & 0x40) == 0);
    *gCdDmaChcr = 0x11000000;
    while (*(volatile s32 *)gCdDmaChcr & 0x01000000) {
    }
    *gComDelay = 0x1325;
    return 0;
}
