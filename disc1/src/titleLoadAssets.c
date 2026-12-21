extern u8 gSystemFlg[];
extern s8 gBgLoadActive[];
extern u8 gTitleMainRoutine;
extern u8 gTitleSubRoutine0;
void copyTitleDataToWork(void);
s32 loadCdModule(s32, s32);
s32 TaskSleep(s32);

/**
 * Title-screen startup step: starts loading a CD data section, waits one frame, then picks the next
 * title main routine from gSystemFlg - the main menu after copying the title work area, or an
 * alternate screen when the disc-change or result flags are set. If the read has not completed it
 * clears the pending flag and parks the title in sub-routine 3 to retry.
 */
void titleLoadAssets(void) {
    s32 systemFlags;
    s32 *pSystemFlg;
    s8 *pBgLoadActive;

    pBgLoadActive = gBgLoadActive;
    pSystemFlg = gSystemFlg;
    *pBgLoadActive = 0;
    *pSystemFlg |= 0x400;
    loadCdModule(1, 1);
    TaskSleep(1);
    *pBgLoadActive = 1;
    if (*pSystemFlg & 0x400) {
        systemFlags = *pSystemFlg & ~0x400;
        *pSystemFlg = systemFlags;
        if (*pSystemFlg & 8) {
            gTitleMainRoutine = 3;
            return;
        }
        if (systemFlags & 0x01000000) {
            gTitleMainRoutine = 5;
            return;
        }
        copyTitleDataToWork();
        gTitleMainRoutine = 1;
        return;
    }
    *pSystemFlg &= 0xFFFDFFFF;
    gTitleSubRoutine0 = 3;
}
