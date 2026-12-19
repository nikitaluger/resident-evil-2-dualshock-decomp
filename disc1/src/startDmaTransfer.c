typedef unsigned char u_char;
typedef struct { s32 madr; s32 bcr; s32 chcr; s32 unk; } DMA_CONTROL;
extern volatile u8 *gCdStatusReg;
extern volatile s32 *gDmaControl;
extern volatile u8 *gDmaInterrupt;
extern char D_80012214[];
extern s32 biosA0Printf(char *arg0, ...);
#define D_800B5490 gCdStatusReg
#define D_800B54A8 gDmaControl
#define D_800B54AC gDmaInterrupt
#define printf biosA0Printf
/**
 * Starts a DMA transfer on a channel. It waits for the channel to become idle (printing a status error
 * after 0x10000 polls), sets or clears that channel's interrupt-enable bit and its enable bit in DPCR,
 * programs the channel's MADR/BCR, waits for the CD data request, then writes CHCR to begin the
 * transfer.
 */
void startDmaTransfer(s32 channel, void* address, u32 blocks, u32 size, u32 control, u_char irqEnable, u32 unused) {
    s32 waitCount;
    s32 enableBit;
    s32 tmp;
    u8 irqBits;
    volatile s32 dummy;
    volatile s32* dmaReg;

    for (waitCount = 0; *(volatile u32*)(0x1F801088 + (channel << 4)) & 0x01000000; waitCount++) {
        if (waitCount == 0x10000) {
            printf(D_80012214,
                   *(volatile u32*)(0x1F801088 + (channel << 4)));
            break;
        }
    }
    if (irqEnable == 1) {
        u8* irqReg = (u8*)D_800B54AC;
        irqBits = irqReg[2];
        irqBits |= 1 << channel;
        irqReg[2] = irqBits;
    } else {
        u8* irqReg = (u8*)D_800B54AC;
        irqBits = irqReg[2];
        irqBits &= ~(1 << channel);
        irqReg[2] = irqBits;
    }
    do {
        dummy = *(volatile s32*)D_800B54AC;
    } while (0);
    tmp = channel << 2;
    tmp = tmp + 3;
    enableBit = 1;
    enableBit = enableBit << tmp;
    dmaReg = &((volatile DMA_CONTROL*)0x1F801080)[channel].madr;
    tmp = *D_800B54A8;
    tmp |= enableBit;
    *D_800B54A8 = tmp;
    *dmaReg++ = (s32)address;
    *dmaReg++ = (blocks << 16) | size;
    while (!(*D_800B5490 & 0x40)) {
    }
    *dmaReg = control;
    do {
        dummy = *dmaReg;
    } while (0);
}
