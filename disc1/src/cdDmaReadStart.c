s32 cdStartDmaRead(s32 madr, s32 bcr);

/**
 * Starts an asynchronous CD DMA read into dst and returns 1 when the read setup call reports success.
 */
s32 cdDmaReadStart(s32 dst, s32 bcr) {
    return cdStartDmaRead(dst, bcr) == 0;
}
