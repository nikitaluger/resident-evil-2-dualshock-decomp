/* identical to func_80089808 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef unsigned char u_char;
typedef struct { s32 madr; s32 bcr; s32 chcr; s32 unk; } DMA_CONTROL;
extern volatile u8 *g_pCdStatus;
extern volatile s32 *g_pDmaDpcr;
extern volatile u8 *g_pDmaDicr;
extern char dmaStatusErrorFmt[];
extern s32 biosPrintf(char *arg0, ...);

/** Programs one DMA channel and starts a transfer.  Waits for the channel to
 *  go idle (reporting a timeout through biosPrintf), toggles the channel's DMA
 *  interrupt enable in DICR, enables it in DPCR, writes MADR and BCR, waits for
 *  the CD interface data-ready bit, then writes CHCR to start the transfer. */
void dmaTransfer(s32 channel, void* memAddr, u32 blockCount, u32 blockSize, u32 chcr, u_char irqEnable, u32 unused) {
    s32 waitCount;
    s32 enableBit;
    s32 tmp;
    u8 irqBits;
    volatile s32 dummy;
    volatile s32* dmaReg;

    for (waitCount = 0; *(volatile u32*)(0x1F801088 + (channel << 4)) & 0x01000000; waitCount++) {
        if (waitCount == 0x10000) {
            biosPrintf(dmaStatusErrorFmt,
                   *(volatile u32*)(0x1F801088 + (channel << 4)));
            break;
        }
    }
    if (irqEnable == 1) {
        u8* dicr = (u8*)g_pDmaDicr;
        irqBits = dicr[2];
        irqBits |= 1 << channel;
        dicr[2] = irqBits;
    } else {
        u8* dicr = (u8*)g_pDmaDicr;
        irqBits = dicr[2];
        irqBits &= ~(1 << channel);
        dicr[2] = irqBits;
    }
    do {
        dummy = *(volatile s32*)g_pDmaDicr;
    } while (0);
    tmp = channel << 2;
    tmp = tmp + 3;
    enableBit = 1;
    enableBit = enableBit << tmp;
    dmaReg = &((volatile DMA_CONTROL*)0x1F801080)[channel].madr;
    tmp = *g_pDmaDpcr;
    tmp |= enableBit;
    *g_pDmaDpcr = tmp;
    *dmaReg++ = (s32)memAddr;
    *dmaReg++ = (blockCount << 16) | blockSize;
    while (!(*g_pCdStatus & 0x40)) {
    }
    *dmaReg = chcr;
    do {
        dummy = *dmaReg;
    } while (0);
}
