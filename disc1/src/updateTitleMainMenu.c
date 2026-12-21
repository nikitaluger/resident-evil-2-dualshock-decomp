extern s32 gPadTrigger;
extern u16 gPadHeld;
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern u8 gTitleSubPhase;
extern u8 gTitleBlinkCounter;
extern u8 gTitleBlinkStep;
extern u8 gTitleSlideCounter;
extern TitleWork gTitleMainRoutine;
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void stageSoundEffect(u32 arg0, void *arg1);
void drawTitleMainMenuRows(u8 arg0, u8 arg1, s32 arg2, s32 arg3);
void updateTitleMenuBlink(void);

/**
 * Per-frame handler for the title screen's four-row main menu. The first call seeds the
 * slide/blink animation state; afterwards it moves the cursor up or down while the pad is
 * held and, on confirm, switches to the sub-screen or transition chosen by the selected row.
 */
void updateTitleMainMenu(void) {
    TitleWork *p;
    s32 menuRow;
    s32 nextSub;

    p = &gTitleMainRoutine;
    if (gTitleSubPhase != 0) {
        if (gTitleSubPhase != 1) {
            return;
        }
        goto main_block;
    }
    gTitleBlinkStep = 2;
    gTitleSlideCounter = 0;
    gTitleBlinkCounter = 0;
    gTitleSubPhase = 1;
main_block:
    if (gSystemFlg < 0) {
        if ((gPadHeld & 0x4000) && (p->cursor < 3)) {
            p->cursor++;
            stageSoundEffect(0x04040000, NULL);
        }
        if ((gPadHeld & 0x1000) && (p->cursor != 0)) {
            p->cursor--;
            stageSoundEffect(0x04040000, NULL);
        }
    }
    updateTitleMenuBlink();
    drawTitleMainMenuRows(p->cursor, 0, 0, 0);
    if ((gKeyTrigger & 0x1000) || (gPadTrigger & 0x800)) {
        menuRow = p->cursor;
        switch (menuRow) {
        case 0:
            p->selectedSubMenu = 0;
            p->nextSubRoutine = 3;
            p->subPhase = 0;
            padVibSet0(7, 0);
            padVibSet1(9, 0xFF, 0);
            padVibFadeSet(4, 0xFF, 0x3C, 0xA);
            return;
        case 1:
            stageSoundEffect(0x04060000, NULL);
            nextSub = 1;
            goto shared;
        case 2:
            stageSoundEffect(0x04060000, NULL);
            p->selectedSubMenu = 2;
            nextSub = 4;
shared:
            p->cursor = 0;
            p->nextSubRoutine = (u8)nextSub;
            p->subPhase = 0;
            p->rookieCount = 0;
            break;
        case 3:
            p->selectedSubMenu = 3;
            p->nextSubRoutine = 3;
            p->subPhase = 0;
            break;
        }
    }
}
