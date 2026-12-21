extern s32 gPadTrigger;
extern u16 gPadHeld;
extern s32 gKeyTrigger[];
extern s32 gSystemFlg;
extern s32 D_80196F98;
extern u8 gTitleMainRoutine[];
extern s8 gTitleNextSubRoutine;
extern u8 gTitleSubPhase;
extern s8 gTitleSubRoutine3;
extern u8 gTitleCursor;
extern s8 gTitleBlinkCounter;
extern s8 gTitleBlinkStep;
extern u8 gTitleSlideCounter;
extern u8 gTitleSlideShade;
extern u8 gTitleSlideShade2;

void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void stageSoundEffect(s32, s32);
void drawTitleMainMenuRows(s32, s32, s32, s32);
void drawTitleGameModeRows(u8);
void updateTitleMenuBlink(void);

/**
 * Handles the title-screen game-mode submenu state machine. Animates the menu highlight in and out,
 * handles left/right option selection and confirm/cancel input, and either returns to the main title
 * selection or starts the game with the chosen mode.
 */
void updateTitleGameModeSelect(void) {
    u8 *pSel = gTitleMainRoutine;
    u8 animStep;
    u8 animStepDown;

    switch (gTitleSubPhase) {
    case 0:
        gTitleSlideShade = 0x80;
        gTitleBlinkStep = 2;
        gTitleSlideCounter = 0;
        gTitleSlideShade2 = 0;
        gTitleBlinkCounter = 0;
        D_80196F98 = 0;
        gTitleSubPhase = 1;
        /* fallthrough */
    case 1:
        {
            u8 moveCnt = pSel[0xA];
            u8 kido = pSel[0xB];
            u8 kido2 = pSel[0xC];
            moveCnt++;
            kido -= 0x10;
            kido2 += 0x10;
            pSel[0xA] = moveCnt;
            animStep = moveCnt;
            pSel[0xB] = kido;
            pSel[0xC] = kido2;
            if ((animStep & 0xFF) == 8) {
                pSel[0xB] = 0;
                pSel[0xC] = 0x80;
                pSel[3]++;
            }
        }
        break;
    case 2:
        if (gSystemFlg < 0) {
            if ((gPadHeld & 0x4000) && (gTitleCursor == 0)) {
                gTitleCursor++;
                stageSoundEffect(0x04040000, 0);
            }
            if ((gPadHeld & 0x1000) && (pSel[7] != 0)) {
                pSel[7]--;
                stageSoundEffect(0x04040000, 0);
            }
        }
        updateTitleMenuBlink();
        if (gKeyTrigger[0] & 0x2000) {
            stageSoundEffect(0x04050000, 0);
            pSel[3] = 3;
        }
        if ((gKeyTrigger[0] & 0x1000) || (gPadTrigger & 0x800)) {
            if (pSel[7] == 0) {
                s32 sysMask = 0x80020;
                *(s8 *)(pSel + 6) = 1;
                *(s8 *)(pSel + 2) = 3;
                gSystemFlg = (gSystemFlg | sysMask) | 0x20000;
                padVibSet0(7, 0);
                padVibSet1(9, 0xFF, 0);
                padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            } else {
                stageSoundEffect(0x04050000, 0);
                pSel[3] = 3;
            }
        }
        break;
    case 3:
        D_80196F98 = 1;
        gTitleBlinkCounter = 0;
        animStepDown = gTitleSlideCounter - 1;
        gTitleSlideCounter = animStepDown;
        gTitleSlideShade += 0x10;
        gTitleSlideShade2 -= 0x10;
        if (!(animStepDown & 0xFF)) {
            gTitleSlideShade = 0x80;
            gTitleSlideShade2 = 0;
            gTitleCursor = 2;
            gTitleNextSubRoutine = 0;
            gTitleSubPhase = 0;
            gTitleSubRoutine3 = 0;
        }
        break;
    }

    drawTitleGameModeRows(pSel[7]);
    drawTitleMainMenuRows(2, 2, 0x21, D_80196F98);
}
