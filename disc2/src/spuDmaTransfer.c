/* identical to func_80078B80 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void spuPrepareDmaRead(void);
void spuDelay(void);
extern u8 *gSpuRegisterBase;
extern volatile s32 *g_spuDmaMadr;
extern volatile s32 *g_spuDmaBcr;
extern volatile s32 *g_spuDmaChcr;
extern s32 gSpuTransferDir;

/**
 * Starts an SPU DMA transfer by programming the SPU transfer address/control registers and the DMA
 * channel for the given RAM address, SPU address, and transfer size.
 */
void spuDmaTransfer(s32 ramAddr, s16 spuAddr, s32 size) {
    *(volatile s16 *)((u8 *)gSpuRegisterBase + 0x1A6) = spuAddr;
    spuDelay();
    *(volatile u16 *)((u8 *)gSpuRegisterBase + 0x1AA) = (u16)(*(volatile u16 *)((u8 *)gSpuRegisterBase + 0x1AA) | 0x30);
    spuDelay();
    spuPrepareDmaRead();
    *g_spuDmaMadr = ramAddr;
    *g_spuDmaBcr = (size << 0x10) | 0x10;
    gSpuTransferDir = 1;
    *g_spuDmaChcr = 0x01000200;
}
