/* identical to func_8008C8D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdPrevSyncCallback;
extern u8 gCdReadBusyFlag[];
extern void cdSetSyncCallback(s32);
extern void CdIssueCommand(s32, s32, s32, s32);

/**
 * Aborts an in-progress CD read: if the read busy flag is set, restores the previous sync callback and
 * issues a CD pause command (9), then clears the busy flag. Called when the read queue is flushed,
 * stopped or a new command is enqueued.
 */
void cdReadReset(void) {
    s32 *busyFlag = gCdReadBusyFlag;

    if (*busyFlag == 1) {
        cdSetSyncCallback(gCdPrevSyncCallback);
        CdIssueCommand(9, 0, 0, -1);
    }
    *busyFlag = 0;
}
