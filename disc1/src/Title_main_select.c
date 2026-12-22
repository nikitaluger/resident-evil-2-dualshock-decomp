void CdRead(s32 arg0, void *arg1, s32 arg2, void *arg3);
void setFadeMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setFadeEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 isFadeDone(s32 arg0);
void TaskSleep(s32 arg0);
void stageSoundEffect(s32 arg0, s32 arg1);
void drawTitleMenu(void);
void updateTitleMainMenu(void);
void updateTitleSelect(void);
void updateTitleGameModeSelect(void);
void updateTitleSoundMenu(void);
void submitTitlePrims(void);
void updateTitleBackground(void);
extern u16 gPadTrigger1;
extern s32 gSystemFlg[];
extern u8 gTitleDemoIndex;
extern char D_800DF390[];
extern u16 gTitleTimer;
extern u16 gTitleKido[];
extern u16 gTitleAdd;
extern u8 gTitleSubRoutine0;
extern u8 gTitleNextSubRoutine;
extern u8 gTitleSubPhase;
extern u8 D_80197006;
extern u16 gTitleFadeValue;
extern u16 gTitleFadeStep;
extern u16 gTitleFadeValue2;
extern u8 jtbl_8019005C[];

/**
 * Runs the title screen main-selection loop state. Updates fade/transition timing, handles demo
 * timeout and button-press transitions, and dispatches the active title sub-state.
 */
void Title_main_select(void) {
    s32 fadeValue;
    u16 *pFadeLevel;
    s32 *pSystemFlg;

    pFadeLevel = gTitleKido;
    *pFadeLevel += gTitleAdd;
    setFadeMode(0x200, 0, 7, 1);
    setFadeEntry(0, *(s16 *)pFadeLevel, 0, 0);
    if (isFadeDone(0) != 0) {
        gTitleAdd = 0;
        fadeValue = -1;
        *pFadeLevel = fadeValue;
    }
    gTitleTimer += 1;
    if (gTitleTimer >= 0x708) {
        if (gTitleTimer == 0x708) {
            fadeValue = 0x100;
            gTitleAdd = fadeValue;
            *pFadeLevel = 0;
        } else {
            if (isFadeDone(0) != 0) {
                setFadeMode(0x200, 0, 7, 1);
                setFadeEntry(0, 0x7FFF, 0, 0);
                pSystemFlg = gSystemFlg;
                *pSystemFlg |= 0x2000;
                CdRead(gTitleDemoIndex + 0x1D7, D_800DF390, 0, jtbl_8019005C);
                gTitleDemoIndex++;
                if (2 < gTitleDemoIndex) {
                    gTitleDemoIndex = 0;
                }
                gTitleSubRoutine0 = 3;
            }
        }
        if ((gPadTrigger1 & 0x9FF) != 0) {
            stageSoundEffect(0x4050000, 0);
            gTitleTimer = 0;
            fadeValue = -0x1000;
            gTitleAdd = fadeValue;
            gTitleSubPhase = 0;
        }
    } else {
        if (gPadTrigger1 != 0) {
            gTitleFadeValue2 = 0x80;
            gTitleFadeValue = 0x80;
            gTitleFadeStep = 0;
            gTitleTimer = 0;
        }
        switch (gTitleNextSubRoutine) {
        case 0:
            updateTitleMainMenu();
            break;
        case 1:
            updateTitleSelect();
            break;
        case 2:
            updateTitleSoundMenu();
            break;
        case 4:
            updateTitleGameModeSelect();
            break;
        case 3:
            gTitleSubRoutine0 = D_80197006 + 2;
            if (gTitleSubRoutine0 != 5) {
                stageSoundEffect(0x4000000, 0);
                setFadeMode(0x100, -0x800, 7, 1);
                while (isFadeDone(0) == 0) {
                    drawTitleMenu();
                    updateTitleBackground();
                    TaskSleep(1);
                }
                setFadeMode(0x200, 0x80, 7, 1);
                setFadeEntry(0, 0x200, 0x101010, 0);
                while (isFadeDone(0) == 0) {
                    drawTitleMenu();
                    updateTitleBackground();
                    TaskSleep(1);
                }
            } else {
                stageSoundEffect(0x4060000, 0);
                setFadeMode(0x200, 0x1800, 7, 1);
                setFadeEntry(0, 0x200, 0x101010, 0);
                while (1) {
                    if (isFadeDone(0) != 0) {
                        break;
                    }
                    updateTitleBackground();
                    drawTitleMenu();
                    TaskSleep(1);
                }
            }
            setFadeMode(0x200, 0, 7, 1);
            setFadeEntry(0, 0x7FFF, 0xFFFFFF, 0);
            TaskSleep(1);
            break;
        }
    }
    submitTitlePrims();
}
