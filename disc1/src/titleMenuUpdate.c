void clearWords(s32 *, s32);
void copyTitleDataToWork(void);
void loadCoreSoundVab(s32, s32);
s32 titleMojiDisp(u8, s32, s32, s32);
s32 titleFadeWait(s32);
extern s32 gSystemFlg;
extern s32 gGameStatusFlags[];
extern s32 D_800D46B8;
extern u8 gTitleMainRoutine[];
extern u8 gTitleSubRoutine0;
extern u8 gTitleSubPhase;
extern u8 gTitleCursor;
extern u8 gTitleFadePhase;

/**
 * Title-screen menu update. Runs the fade-in phase, then dispatches on the menu cursor: each entry
 * switches the title main routine and sub-routine, and the last one resets the game status area and
 * loads the core sound bank. The menu text is redrawn every frame.
 */
void titleMenuUpdate(void) {
    u8 *titleWork;
    s32 subPhase;
    s32 var_a0;
    s32 *pf;

    titleWork = gTitleMainRoutine;
    subPhase = gTitleSubPhase & 0xFF;
    switch (subPhase) {
    case 0:
        gTitleFadePhase = 0;
        gTitleSubPhase += 1;
    case 1:
        if (titleWork[7] < 2U) {
            if (titleFadeWait(0) != 0) {
                titleWork[3] = titleWork[3] + 1;
            }
        } else {
            if (titleFadeWait(1) != 0) {
                titleWork[3] = titleWork[3] + 1;
            }
        }
        break;
    case 2:
        switch (gTitleCursor) {
        case 1:
            titleWork[0] = 2;
            gTitleSubRoutine0 = 3;
            gGameStatusFlags[-25] |= 0x20000;
            break;
        case 0:
            titleWork[0] = 2;
            gTitleSubRoutine0 = 2;
            break;
        case 2:
            titleWork[0] = 7;
            break;
        case 3:
            D_800D46B8 = 0;
            gGameStatusFlags[0] = 0;
            clearWords(&gGameStatusFlags[0], 0x1419);
            gSystemFlg &= 0xFEFFFFFF;
            loadCoreSoundVab(0x11, 0);
            copyTitleDataToWork();
            titleWork[0] = 1;
            break;
        }
        break;
    }
    titleMojiDisp(titleWork[7], 3, 0, 0);
}
