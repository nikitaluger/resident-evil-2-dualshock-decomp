/* identical to func_80086E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 cdCommandWait();

extern s32 gCdCommandState[];
extern s32 g_cdSyncCallback;
extern u8 g_cdLastStatus;

/**
 * Issues a CD command with retries. It waits for a pending transfer of the same command first, then
 * tries up to four times, saving and restoring the sync callback around each attempt; returns 1 on
 * success or 0 once every attempt failed.
 */
s32 cdIssueCommandRetry(u8 arg0, s32 arg1, s32 arg2) {
    s32 retries;
    s32 cmd;
    s32 *cmdState;
    s32 *pState;
    s32 savedCallback;
    s32 result;

    cmd = arg0 & 0xFF;
    cmdState = gCdCommandState;
    savedCallback = g_cdSyncCallback;
    retries = 3;
    pState = &cmdState[cmd];
    result = 0;
    do {
        g_cdSyncCallback = 0;
        if ((cmd != 1) && (g_cdLastStatus & 0x10)) {
            cdCommandWait(1, 0, 0, 0);
        }
        if ((arg1 != 0) && (*pState != 0) && (cdCommandWait(2, arg1, arg2, 0) != 0)) {
            goto retry;
        }
        g_cdSyncCallback = savedCallback;
        if (cdCommandWait(arg0 & 0xFF, arg1, arg2, 0) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--retries != -1);
    g_cdSyncCallback = savedCallback;
    result = -1;
done:
    return result + 1;
}
