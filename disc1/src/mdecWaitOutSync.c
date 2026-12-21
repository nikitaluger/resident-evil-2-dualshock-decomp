/* adapted from similar verified C in mdecWaitInSync (matched), with its names changed by decompdecomp */
extern s32 *pMdecOutDmaChcr;
extern s32 strMdecOutSync;
s32 mdecSyncTimeout(s32 *arg0);

/**
 * Polls the MDEC output DMA channel control register until bit 0x1000000 (DMA busy) clears, with a
 * 0x100000-iteration timeout. Returns 0 on success; on timeout it reports through
 * mdecSyncTimeout("MDEC_out_sync") and returns -1.
 */
s32 mdecWaitOutSync(void) {
    volatile s32 timeout;

    timeout = 0x100000;
    if ((*pMdecOutDmaChcr & 0x1000000) != 0) {
        do {
            timeout -= 1;
            if (timeout == -1) {
                mdecSyncTimeout(&strMdecOutSync);
                return -1;
            }
        } while ((*pMdecOutDmaChcr & 0x1000000) != 0);
    }
    return 0;
}
