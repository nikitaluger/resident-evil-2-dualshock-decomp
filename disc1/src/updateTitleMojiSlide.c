void setFadeEntry();
void clearFadeSlot();
void titleMojiDisp();
extern u16 gKeyPressed;
extern u8 gTitleMainRoutine[];
extern u8 gTitleNextSubRoutine;
extern s16 gTitleTimer;
extern s16 gTitleKido;

/**
 * Title-screen moji slide step: drives the logo fade position from Kido (falling by 4, or 0x20 once a
 * key press is queued) and, when it reaches zero, arms the 0x20-frame timer, advances sub-routine 0
 * and stops the fade. Draws the title moji with the current sub-routine value.
 */
void updateTitleMojiSlide(void) {
    u8 *pTitle;

    pTitle = gTitleMainRoutine;
    setFadeEntry(3, gTitleKido << 7, 0, 0);
    if (gKeyPressed & 0x9FF) {
        gTitleTimer = 0x20;
        gTitleNextSubRoutine = 1;
    }
    if (gTitleNextSubRoutine == 0) {
        gTitleKido = (u16)gTitleKido - 4;
    } else {
        gTitleKido = (u16)gTitleKido - 0x20;
    }
    if (*(s16 *)(pTitle + 0x12) <= 0) {
        if (pTitle[2] == 0) {
            *(s16 *)(pTitle + 0x10) = 0x20;
        }
        *(s16 *)(pTitle + 0x12) = 0;
        pTitle[2] = 0;
        pTitle[1] += 1;
        clearFadeSlot(3);
    }
    titleMojiDisp(0, pTitle[2], 0, 0);
}
