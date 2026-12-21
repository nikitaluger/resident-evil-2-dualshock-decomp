/* identical to func_80094D58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gMdecCtrl;
extern s32 gMdecTimeoutErr;
s32 mdecSyncTimeout(s32 *arg0);

/* Waits for the MDEC sync/busy bit to clear, counting down a timeout.
 * Returns 0 on success, or -1 on timeout after reporting the error via mdecSyncTimeout. */
s32 waitMdecSync(void) {
    volatile s32 timeoutLeft;

    timeoutLeft = 0x100000;
    if ((*gMdecCtrl & 0x20000000) != 0) {
        do {
            timeoutLeft -= 1;
            if (timeoutLeft == -1) {
                mdecSyncTimeout(&gMdecTimeoutErr);
                return -1;
            }
        } while ((*gMdecCtrl & 0x20000000) != 0);
    }
    return 0;
}
