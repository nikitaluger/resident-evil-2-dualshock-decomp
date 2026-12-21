/* adapted from similar verified C in spuSetAccessDelay (matched), with its names changed by decompdecomp */
extern volatile s32 *pSpuAccessDelay;

/**
 * "Sets the SPU common-delay register for a DMA write transfer (clears the delay field and sets the
 * write-mode timing bits)."
 */
void spuSetDmaWriteAccessDelay(void) {
    *pSpuAccessDelay = (*pSpuAccessDelay & 0xF0FFFFFF) | 0x20000000;
}
