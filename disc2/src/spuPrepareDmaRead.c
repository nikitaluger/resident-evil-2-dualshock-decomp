/* identical to func_80079160 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gSpuDmaDelayReg;
extern volatile s32 *gSpuDmaDelayReg;

/**
 * Programs the SPU DMA delay register before a transfer: bits 24-27 are set to 2 while bit 29 stays
 * set. Its companion func_800790EC selects 0 in the same field.
 */
void spuPrepareDmaRead(void) {
    *gSpuDmaDelayReg = (*gSpuDmaDelayReg & 0xF0FFFFFF) | 0x22000000;
}
