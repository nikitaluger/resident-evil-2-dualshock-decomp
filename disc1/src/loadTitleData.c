extern s32 gSystemFlg[];
extern s8 gBgLoadActive;
extern s8 gTitleMainRoutine;
void loadCdModule(s32, s32);
void TaskSleep(s32);
void copyTitleDataToWork(void);

/**
 * Loads the title-screen data from CD: raises the system busy flag, loads CD module 1/4, sleeps one
 * tick, marks the background load active, clears the busy flag, copies the title data into the work
 * area and advances the title main routine.
 */
void loadTitleData(void) {
    gSystemFlg[0] |= 0x08000000;
    loadCdModule(1, 4);
    TaskSleep(1);
    gBgLoadActive = 1;
    gSystemFlg[0] &= 0xF7FFFFFF;
    copyTitleDataToWork();
    gTitleMainRoutine = 1;
}
