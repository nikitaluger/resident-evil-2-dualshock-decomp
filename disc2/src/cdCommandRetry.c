extern s32 gCdCommandState[];
extern s32 g_cdSyncCallback;
extern u8 g_cdLastStatus;
s32 cdSyncWait(s32 arg0, s32 arg1);
s32 cdCommandWait(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Sends a CD-ROM command with up to three retries. It saves the sync callback,
 * pre-issues command 2 (set location) when a parameter block is given and the
 * command's table entry is set, then issues the command and stops retrying once
 * it succeeds. Finally it waits for the drive sync and returns 1 when the drive
 * reached status 2, 0 otherwise.
 */
s32 cdCommandRetry(u8 com, s32 param, s32 result) {
    s32 comIndex;
    s32 savedCallback;
    s32 retries;
    s32 failed;
s32 __repair_result_var_v0;
    s32 *pState;
    s32 *pStateTable;

    comIndex = com & 0xFF;
    pStateTable = &gCdCommandState[0];
    savedCallback = g_cdSyncCallback;
    retries = 3;
    pState = &pStateTable[comIndex];
loop_1:
    g_cdSyncCallback = 0;
    if ((comIndex != 1) && (g_cdLastStatus & 0x10)) {
        cdCommandWait(1, 0, 0, 0);
    }
    if ((param != 0) && (*pState != 0) && (cdCommandWait(2, param, result, 0) != 0)) {
        goto dec;
    }
    g_cdSyncCallback = savedCallback;
    __repair_result_var_v0 = cdCommandWait(com & 0xFF, param, result, 0);
    if (__repair_result_var_v0 == 0) {
        failed = 0;
        goto end;
    }
dec:
    retries -= 1;
    failed = -1;
    if (retries != -1) {
        goto loop_1;
    }
    g_cdSyncCallback = savedCallback;
end:
    if (failed != 0) {
        return 0;
    }
    return cdSyncWait(0, result) == 2;
}
