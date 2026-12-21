extern s32 *pMdecCtrl;
extern s32 strMdecInSync;
s32 mdecSyncTimeout(s32 *arg0);

/**
 * Polls the MDEC control register until bit 0x20000000 clears, with a 0x100000-iteration timeout.
 * Returns 0 on success; on timeout it reports through mdecSyncTimeout("MDEC_in_sync") and returns -1.
 */
s32 mdecWaitInSync(void) {
    volatile s32 timeout;

    timeout = 0x100000;
    if ((*pMdecCtrl & 0x20000000) != 0) {
        do {
            timeout -= 1;
            if (timeout == -1) {
                mdecSyncTimeout(&strMdecInSync);
                return -1;
            }
        } while ((*pMdecCtrl & 0x20000000) != 0);
    }
    return 0;
}
