extern s32 gCdCmdNeedsLoc[];
extern s32 gCdCallbackSync;
extern u8 gCdStatus;
s32 CdSync(s32 arg0, s32 arg1);
s32 cdIssueCommandSync(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Issues a CD-ROM command with up to four attempts: when a location parameter
 * is supplied and the command needs one, it seeks there (Setloc) first, and it
 * temporarily masks the sync callback while the command is issued. Returns 1
 * when the final wait reports the command completed (sync status 2), else 0.
 */
s32 cdCommandWithRetry(u8 cmd, s32 loc, s32 result) {
    s32 cmdId;
    s32 savedSyncCallback;
    s32 retries;
    s32 cmdFailed;
s32 __repair_result_var_v0;
    s32 *pNeedsLoc;
    s32 *pCmdTable;

    cmdId = cmd & 0xFF;
    pCmdTable = &gCdCmdNeedsLoc[0];
    savedSyncCallback = gCdCallbackSync;
    retries = 3;
    pNeedsLoc = &pCmdTable[cmdId];
loop_1:
    gCdCallbackSync = 0;
    if ((cmdId != 1) && (gCdStatus & 0x10)) {
        cdIssueCommandSync(1, 0, 0, 0);
    }
    if ((loc != 0) && (*pNeedsLoc != 0) && (cdIssueCommandSync(2, loc, result, 0) != 0)) {
        goto dec;
    }
    gCdCallbackSync = savedSyncCallback;
    __repair_result_var_v0 = cdIssueCommandSync(cmd & 0xFF, loc, result, 0);
    if (__repair_result_var_v0 == 0) {
        cmdFailed = 0;
        goto end;
    }
dec:
    retries -= 1;
    cmdFailed = -1;
    if (retries != -1) {
        goto loop_1;
    }
    gCdCallbackSync = savedSyncCallback;
end:
    if (cmdFailed != 0) {
        return 0;
    }
    return CdSync(0, result) == 2;
}
