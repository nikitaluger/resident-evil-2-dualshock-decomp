void loadTitleMojiBackground(void);
void copyTitleDataToWork(void);
void TaskSleep(s32);
void initMovieWork(s32);
void closeBgmAndVabs(void);
void loadCoreSoundVab(s32, s32);

extern s32 gSystemFlg;
extern s8 gBgLoadActive;
extern u8 gBgLoadState;
extern u8 D_800DFD5B;
extern s8 gTitleMainRoutine;

/**
 * Title startup routine. Initializes the sound driver and core sound bank,
 * kicks the movie state, and when the system requests it runs the opening
 * movie to completion and clears the request flag. It then loads the title
 * background/resources and selects the next title main routine (1, 3 or 5)
 * from the system flags.
 */
void titleStartup(void) {
    u8 *pMovieState;
    s32 sysFlags;
    s8 *pMainRoutine;

    closeBgmAndVabs();
    loadCoreSoundVab(0x11, 0);
    pMovieState = &gBgLoadState;
    *pMovieState = 2;
    TaskSleep(1);
    if (gSystemFlg & 2) {
        loadTitleMojiBackground();
        if (*pMovieState != 0) {
            do {
                TaskSleep(1);
            } while (gBgLoadState != 0);
        }
        initMovieWork(0);
        while (gSystemFlg & 0x200) {
            TaskSleep(1);
        }
        copyTitleDataToWork();
        if (D_800DFD5B == 2) {
            s32 *pSysFlags = &gSystemFlg;
            *pSysFlags &= ~2;
        }
    } else {
        loadTitleMojiBackground();
        copyTitleDataToWork();
    }
    gBgLoadActive = 1;
    sysFlags = gSystemFlg;
    pMainRoutine = &gTitleMainRoutine;
    *pMainRoutine = 1;
    if (sysFlags & 8) {
        *pMainRoutine = 3;
    }
    if (sysFlags & 0x01000000) {
        *pMainRoutine = 5;
    }
}
