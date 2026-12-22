/* identical to func_8019315C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gSysFlag[];
extern s8 gSelectScreenFlag[];
extern u8 titleWork;
extern u8 gTitleRoutineIndex;
void copyTitleAssets(void);
s32 loadCdTask(s32, s32);
s32 taskSleep(s32);

/**
 * Title-screen asset loader. Starts a CD read of the title resource and clears the load flag while it
 * runs, then restores it and picks the next title main routine from the system flags: enter the title
 * screen, reinitialize it, or run the normal title init. When the read did not complete it just starts
 * the fade-out.
 */
void titleLoadAssets(void) {
    s32 newSysFlag;
    s32 *pSysFlag;
    s8 *pLoadFlag;

    pLoadFlag = gSelectScreenFlag;
    pSysFlag = gSysFlag;
    *pLoadFlag = 0;
    *pSysFlag |= 0x400;
    loadCdTask(1, 1);
    taskSleep(1);
    *pLoadFlag = 1;
    if (*pSysFlag & 0x400) {
        newSysFlag = *pSysFlag & ~0x400;
        *pSysFlag = newSysFlag;
        if (*pSysFlag & 8) {
            titleWork = 3;
            return;
        }
        if (newSysFlag & 0x01000000) {
            titleWork = 5;
            return;
        }
        copyTitleAssets();
        titleWork = 1;
        return;
    }
    *pSysFlag &= 0xFFFDFFFF;
    gTitleRoutineIndex = 3;
}
