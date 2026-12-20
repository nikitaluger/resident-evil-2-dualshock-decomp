s32 cdIssueCommandSync();

extern s32 gCdCmdNeedsLoc[];
extern s32 gCdCallbackSync;
extern u8 gCdStatus;

/**
 * Issues a CD-ROM command synchronously, retrying up to four times. While retrying it masks the sync
 * callback: it pauses the drive when the status is busy and issues a Setloc with the parameter when
 * the command needs a location. Returns 1 when the command completed, 0 when every attempt failed.
 */
s32 cdIssueCommandWithRetry(u8 cmd, s32 param, s32 unused) {
    s32 retries;
    s32 cmdNo;
    s32 *cmdNeedsLoc;
    s32 *needsLoc;
    s32 savedCallback;
    s32 status;

    cmdNo = cmd & 0xFF;
    cmdNeedsLoc = gCdCmdNeedsLoc;
    savedCallback = gCdCallbackSync;
    retries = 3;
    needsLoc = &cmdNeedsLoc[cmdNo];
    status = 0;
    do {
        gCdCallbackSync = 0;
        if ((cmdNo != 1) && (gCdStatus & 0x10)) {
            cdIssueCommandSync(1, 0, 0, 0);
        }
        if ((param != 0) && (*needsLoc != 0) && (cdIssueCommandSync(2, param, 0, 0) != 0)) {
            goto retry;
        }
        gCdCallbackSync = savedCallback;
        if (cdIssueCommandSync(cmd & 0xFF, param, 0, 1) == 0) {
            goto done;
        }
    retry:
        ;
    } while (--retries != -1);
    gCdCallbackSync = savedCallback;
    status = -1;
done:
    return status + 1;
}
