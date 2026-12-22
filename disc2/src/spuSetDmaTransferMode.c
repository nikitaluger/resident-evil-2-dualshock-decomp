/* identical to func_800790D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *g_pSpuDmaControl;
/* Selects the SPU DMA transfer mode: clears the 3-bit mode field (bits 16-18) of the SPU control register pointed to by g_pSpuDmaControl, then sets mode 3 when useAlternateMode is non-zero or mode 5 otherwise. */ void spuSetDmaTransferMode(s32 useAlternateMode) {
    *g_pSpuDmaControl &= 0xFFF8FFFF;
    if (useAlternateMode != 0) {
        *g_pSpuDmaControl |= 0x30000;
    } else {
        *g_pSpuDmaControl |= 0x50000;
    }
}
