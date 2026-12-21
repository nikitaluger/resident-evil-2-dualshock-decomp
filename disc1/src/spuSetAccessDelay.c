extern volatile s32 *pSpuAccessDelay;

/**
 * "Sets the SPU common-delay register for a DMA read transfer (clears the delay field and sets the
 * read-mode timing bits)."
 */
void spuSetAccessDelay(void) {
    *pSpuAccessDelay = (*pSpuAccessDelay & 0xF0FFFFFF) | 0x22000000;
}
