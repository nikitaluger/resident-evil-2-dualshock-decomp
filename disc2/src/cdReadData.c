s32 cdDmaTransfer(s32 dst, s32 wordCount); /* extern */

/**
 * Reads one block of CD data into `dst` by running a CD DMA transfer of
 * `wordCount` words.  Returns non-zero (1) when the transfer finished without
 * error, so callers retry while it returns 0.
 */
s32 cdReadData(s32 dst, s32 wordCount) {
    return cdDmaTransfer(dst, wordCount) == 0;
}
