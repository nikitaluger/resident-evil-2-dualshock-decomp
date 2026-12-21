/* identical to func_80191958 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80191AC0(void);
void func_80191B28(void);
void taskSleep(s32);
void initMovieWork(s32);
void stopAllSeqAndCloseVabs(void);
void loadSeCoreVab(s32, s32);

extern s32 gSysFlag;
extern s8 D_800DFD0F;
extern u8 D_800DFD11;
extern u8 D_800DFD13;
extern u8 titleWork;

/** Title entry task. Stops all sequences and closes every VAB, loads the core
 * VAB, initializes movie work, waits while a movie flag is set, then sets up
 * the title work state (logo/extra/result) based on sysflags. */
void titleEntryTask(void) {
    u8 *flagPtr;
    s32 sysFlag;
    s8 *workPtr;

    stopAllSeqAndCloseVabs();
    loadSeCoreVab(0x11, 0);
    flagPtr = &D_800DFD11;
    *flagPtr = 2;
    taskSleep(1);
    if (gSysFlag & 2) {
        func_80191AC0();
        if (*flagPtr != 0) {
            do {
                taskSleep(1);
            } while (D_800DFD11 != 0);
        }
        initMovieWork(0);
        while (gSysFlag & 0x200) {
            taskSleep(1);
        }
        func_80191B28();
        if (D_800DFD13 == 2) {
            s32 *sysFlagPtr = &gSysFlag;
            *sysFlagPtr &= ~2;
        }
    } else {
        func_80191AC0();
        func_80191B28();
    }
    D_800DFD0F = 1;
    sysFlag = gSysFlag;
    workPtr = &titleWork;
    *workPtr = 1;
    if (sysFlag & 8) {
        *workPtr = 3;
    }
    if (sysFlag & 0x01000000) {
        *workPtr = 5;
    }
}
