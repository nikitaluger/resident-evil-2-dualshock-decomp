/* identical to func_8008C1C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8008C158 (matched), with its names changed by decompdecomp */
s32 CdIssueCommand(s32, s32, s32, s32);
s32 CdSyncResult(s32, s32);

/**
 * Issues a CD-ROM command and blocks until the drive finishes it. Returns 1 when the command completes
 * successfully (sync status 2), or 0 on issue failure / other status.
 */
s32 CdControlAndWait(s32 com, s32 param, s32 result) {
    s32 status;
    s32 cmdId;

    cmdId = CdIssueCommand(com & 0xFF, param, 0, 0);
    if (cmdId == 0) {
        return 0;
    }
    do {
        status = CdSyncResult(cmdId, result) & 0xFF;
    } while (status == 0);
    return status == 2;
}
