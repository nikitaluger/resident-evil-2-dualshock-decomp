/* identical to func_80086F94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 cdCommandWait();

extern s32 gCdCommandState[];
extern s32 g_cdSyncCallback;
extern u8 g_cdLastStatus;

/**
 * Issues a CD command with up to four retries without waiting for it to finish: it drains any pending
 * command of the same kind, pre-issues the set-location command when a parameter block is given, and
 * saves/restores the sync callback around each attempt. Returns 1 when the command was issued, 0 when
 * every attempt failed.
 */
s32 cdIssueCommandNoWaitRetry(u8 com, s32 param, s32 resultBuf) {
    s32 retries;
    s32 comIndex;
    s32 *stateTable;
    s32 *state;
    s32 savedCallback;
    s32 failed;

    comIndex = com & 0xFF;
    stateTable = gCdCommandState;
    savedCallback = g_cdSyncCallback;
    retries = 3;
    state = &stateTable[comIndex];
    failed = 0;
    do {
        g_cdSyncCallback = 0;
        if ((comIndex != 1) && (g_cdLastStatus & 0x10)) {
            cdCommandWait(1, 0, 0, 0);
        }
        if ((param != 0) && (*state != 0) && (cdCommandWait(2, param, 0, 0) != 0)) {
            goto retry;
        }
        g_cdSyncCallback = savedCallback;
        if (cdCommandWait(com & 0xFF, param, 0, 1) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--retries != -1);
    g_cdSyncCallback = savedCallback;
    failed = -1;
done:
    return failed + 1;
}
