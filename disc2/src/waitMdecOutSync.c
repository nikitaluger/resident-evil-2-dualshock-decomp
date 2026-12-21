/* identical to func_80094DF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80094D58 (matched), with its names changed by decompdecomp */
extern s32 *g_mdecOutChcr;
extern s32 gMdecOutSyncErr;
s32 mdecSyncTimeout(s32 *arg0);

/**
 * Waits for the MDEC output DMA channel to become idle, returning 0 on success or -1 after a timeout.
 */
s32 waitMdecOutSync(void) {
    volatile s32 timeout;

    timeout = 0x100000;
    if ((*g_mdecOutChcr & 0x1000000) != 0) {
        do {
            timeout -= 1;
            if (timeout == -1) {
                mdecSyncTimeout(&gMdecOutSyncErr);
                return -1;
            }
        } while ((*g_mdecOutChcr & 0x1000000) != 0);
    }
    return 0;
}
