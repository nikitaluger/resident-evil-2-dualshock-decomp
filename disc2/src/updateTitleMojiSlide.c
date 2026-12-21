/* identical to updateTitleMojiSlide in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void fadeAdjust();
void stopFade();
void drawTitleMoji();
extern u16 pad1Trigger;
extern u8 titleWork[];
extern u8 g_titleFadeState;
extern s16 gTitleTimer;
extern s16 g_titleFadeLevel;

/**
 * Advances the title-screen moji slide: adjusts the title fade from the current fade level, restarts
 * the slide on a pad press, counts the slide timer down, and advances to the next moji when it
 * expires. Called from the title task; redraws through drawTitleMoji.
 */
void updateTitleMojiSlide(void) {
    u8 *pTitle;

    pTitle = titleWork;
    fadeAdjust(3, g_titleFadeLevel << 7, 0, 0);
    if (pad1Trigger & 0x9FF) {
        gTitleTimer = 0x20;
        g_titleFadeState = 1;
    }
    if (g_titleFadeState == 0) {
        g_titleFadeLevel = (u16)g_titleFadeLevel - 4;
    } else {
        g_titleFadeLevel = (u16)g_titleFadeLevel - 0x20;
    }
    if (*(s16 *)(pTitle + 0x12) <= 0) {
        if (pTitle[2] == 0) {
            *(s16 *)(pTitle + 0x10) = 0x20;
        }
        *(s16 *)(pTitle + 0x12) = 0;
        pTitle[2] = 0;
        pTitle[1] += 1;
        stopFade(3);
    }
    drawTitleMoji(0, pTitle[2], 0, 0);
}
