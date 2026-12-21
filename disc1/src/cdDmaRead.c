s32 cdDmaTransfer(s32 madr, s32 bcr);

/**
 * Starts a synchronous CD DMA transfer into dst and returns 1 when the transfer call reports success.
 */
s32 cdDmaRead(s32 dst, s32 bcr) {
    return cdDmaTransfer(dst, bcr) == 0;
}
