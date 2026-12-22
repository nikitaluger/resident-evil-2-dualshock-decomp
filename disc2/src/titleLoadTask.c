/* identical to func_80193250 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSysFlag[];
extern s8 gSelectScreenFlag;
extern s8 titleWork;
void loadCdTask(s32, s32);
void taskSleep(s32);
void copyTitleAssets(void);

/**
 * Title load task: loads CD record 4 into task slot 1, sleeps a frame, then clears the
 * SYS_FLAG_TITLE_LOADING bit, copies the title-screen assets and marks titleWork done.
 */
void titleLoadTask(void) {
    gSysFlag[0] |= SYS_FLAG_TITLE_LOADING;
    loadCdTask(1, 4);
    taskSleep(1);
    gSelectScreenFlag = 1;
    gSysFlag[0] &= ~SYS_FLAG_TITLE_LOADING;
    copyTitleAssets();
    titleWork = 1;
}
