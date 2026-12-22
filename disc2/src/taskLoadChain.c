/* identical to func_80031F00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gCdLoadFileNo[];
extern s32 gCdLoadTaskFunc[];
extern s32 *gCdLoadDestPtr[];
extern char gCdChainLabel[];

s32 cdReadSectors(s32, s32, s32, char *);
void taskExitAndChain(s32);

/**
 * Loads the CD file for the given task-table entry into its destination buffer, then chains execution
 * to that entry's task function.
 */
void taskLoadChain(s32 entryIndex) {
    cdReadSectors(gCdLoadFileNo[entryIndex * 3], *gCdLoadDestPtr[entryIndex * 3], 0, gCdChainLabel);
    taskExitAndChain(gCdLoadTaskFunc[entryIndex * 3]);
}
