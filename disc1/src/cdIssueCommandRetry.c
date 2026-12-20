s32 cdIssueCommandSync();

extern s32 gCdCmdNeedsLoc[];
extern s32 gCdCallbackSync;
extern u8 gCdStatus;

/**
 * Issues a CD command with up to four attempts. Each attempt clears gCdCallbackSync, sends a Setloc
 * first when the command table says it needs a location and the CD status has a pending parameter,
 * then issues the command; the saved sync value is restored afterwards. Returns 1 when the command was
 * accepted, 0 when every attempt failed.
 */
s32 cdIssueCommandRetry(u8 cmd, s32 param, s32 result) {
    s32 retries;
    s32 cmdIdx;
    s32 *needsLocTbl;
    s32 *needsLoc;
    s32 savedSync;
    s32 ret;

    cmdIdx = cmd & 0xFF;
    needsLocTbl = gCdCmdNeedsLoc;
    savedSync = gCdCallbackSync;
    retries = 3;
    needsLoc = &needsLocTbl[cmdIdx];
    ret = 0;
    do {
        gCdCallbackSync = 0;
        if ((cmdIdx != 1) && (gCdStatus & 0x10)) {
            cdIssueCommandSync(1, 0, 0, 0);
        }
        if ((param != 0) && (*needsLoc != 0) && (cdIssueCommandSync(2, param, result, 0) != 0)) {
            goto retry;
        }
        gCdCallbackSync = savedSync;
        if (cdIssueCommandSync(cmd & 0xFF, param, result, 0) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--retries != -1);
    gCdCallbackSync = savedSync;
    ret = -1;
done:
    return ret + 1;
}
