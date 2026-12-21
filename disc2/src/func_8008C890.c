/* identical to func_8008C8D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdPrevSyncCallback;
extern u8 gCdReadBusyFlag[];
extern void cdSetSyncCallback(s32);
extern void CdIssueCommand(s32, s32, s32, s32);

void func_8008C890(void) {
    s32 *p = gCdReadBusyFlag;

    if (*p == 1) {
        cdSetSyncCallback(gCdPrevSyncCallback);
        CdIssueCommand(9, 0, 0, -1);
    }
    *p = 0;
}
