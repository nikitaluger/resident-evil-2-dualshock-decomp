/* identical to func_80079134 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *gSpuDmaDelayReg;
/* adapted from similar verified C in func_80079160 (matched), with its names changed by decompdecomp */
extern volatile s32 *gSpuDmaDelayReg;

/**
 * Sets the SPU DMA delay register for a RAM-to-SPU (write) transfer before the DMA channel is started.
 */
void spuPrepareDmaWrite(void) {
    *gSpuDmaDelayReg = (*gSpuDmaDelayReg & 0xF0FFFFFF) | 0x20000000;
}
