/* identical to func_8008C1C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8008C158 (matched), with its names changed by decompdecomp */
s32 CdIssueCommand(s32, s32, s32, s32);
s32 CdSyncResult(s32, s32);

/**
 * Issues a CD-ROM command and blocks until completion, returning non-zero on success (sync result 2).
 */
s32 CdControlB(s32 cmd, s32 param, s32 result) {
    s32 syncStatus;
    s32 handle;

    handle = CdIssueCommand(cmd & 0xFF, param, 0, 0);
    if (handle == 0) {
        return 0;
    }
    do {
        syncStatus = CdSyncResult(handle, result) & 0xFF;
    } while (syncStatus == 0);
    return syncStatus == 2;
}
