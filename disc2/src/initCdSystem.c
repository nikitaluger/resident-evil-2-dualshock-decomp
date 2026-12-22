/* identical to initCdSystem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gCd[];
extern s32 gGameStatusFlag[];
extern u8 gCdModeTable;
s32 initCdCommandQueue(void);
void cdSetDebugLevel(s32 arg0);
void cdSetSyncCallback(s32 arg0);
void cdSetReadyCallback(s32 arg0);
s32 CdIssueCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void setCdOutputMode(s32 arg0);

/* CD system initialization: clears all 12 ring slots (status and size fields), waits for the command queue to become ready, clears the CD busy flag, registers sync/ready callbacks, issues the Cd SetCallback command with the callback table, then resets the CD work state and volume and starts CD processing. */ void initCdSystem(void) {
    u32 idx;
    u8 *cd;

    cd = gCd;
    for (idx = 12; idx != 0;) {
        idx--;
        (cd + idx)[0x85C] = 0;
        *(u16 *)(cd + 0x868 + idx * 2) = 0;
    }
    while (initCdCommandQueue() == 0) {
    }
    gGameStatusFlag[0] &= ~0x20;
    cdSetDebugLevel(0);
    cdSetSyncCallback(0);
    cdSetReadyCallback(0);
    while (CdIssueCommand(0xE, &gCdModeTable, 0, -1) == 0) {
    }
    cd[0] = 0;
    cd[1] = 0;
    cd[0x34] = 0;
    *(s32 *)(cd + 0x850) = 0x78;
    setCdOutputMode(1);
}
