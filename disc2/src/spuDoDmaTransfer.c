/* identical to func_80078EBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 g_spuMemAddr;
extern s32 g_spuDmaDirect;
extern s32 g_spuAddrShift;
void spuWriteDma(s32 spuAddr, s32 size);
void spuTransfer(s32 mode, ...);

/**
 * SPU DMA transfer: when direct DMA is enabled, writes through spuWriteDma;
 * otherwise issues the queued SPU transfer commands (set address, then transfer
 * size bytes) and returns the transferred size.
 */
s32 spuDoDmaTransfer(s32 spuAddr, s32 size) {
    if (g_spuDmaDirect != 0) {
        spuWriteDma(spuAddr, size);
        return size;
    }
    spuTransfer(2, g_spuMemAddr << g_spuAddrShift);
    spuTransfer(1);
    spuTransfer(3, spuAddr, size);
    return size;
}
