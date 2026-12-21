void CdRead(s32, s32, s32, void *);
void bgSetMode(s32, s32);
void setFadeMode(s32, s32, s32, s32);
void setFadeEntry(s32, s32, s32, s32);
void clearFadeSlot(s32);
void loadCoreSoundVab(s32, s32);
void Mapping_tim(s32);
void initTitleSprites(void);
extern s32 gSystemFlg;
extern s16 gTimVramXCursor;
extern s8 gMainVloop;
extern s8 gBgLoadActive;
extern u8 D_80190080[];
extern u8 D_8019008C[];
extern u8 D_80190098[];
extern u8 D_801900A4[];
extern u8 gTitleMainRoutine[];

#define TITLE_TIM_BUF 0x8011A000
#define TITLE_SPRITE_TIM_BUF 0x80198000

/**
 * Initializes the title screen for the current mode: stops the main loop, loads
 * the mode's sound bank and both title TIM archives from CD, maps the first TIM,
 * sets up the sprite/background layers and resets the title work state before
 * advancing to the next main routine.
 */
void initTitleScreen(void) {
    TitleWork *pTitle = (TitleWork *)gTitleMainRoutine;

    gMainVloop = 0;
    if (gSystemFlg & 1) {
        loadCoreSoundVab(0x13, 0);
        CdRead(0xE7, TITLE_TIM_BUF, 0, D_80190080);
    } else {
        loadCoreSoundVab(0x12, 0);
        CdRead(0xD1, TITLE_TIM_BUF, 0, D_8019008C);
    }
    gTimVramXCursor = 0x1C0B;
    Mapping_tim(TITLE_TIM_BUF);
    gBgLoadActive = 1;
    setFadeMode(0x203, 0, 7, 0);
    setFadeEntry(3, 0x7C00, 0, 0);
    if (gSystemFlg & 1) {
        CdRead(0xE4, TITLE_SPRITE_TIM_BUF, 0, D_80190098);
    } else {
        CdRead(0xE3, TITLE_SPRITE_TIM_BUF, 0, D_801900A4);
    }
    initTitleSprites();
    pTitle->blinkStep = 2;
    pTitle->bgY = 0xF0;
    pTitle->fadeValue = 0;
    pTitle->fadeStep = 0;
    pTitle->fadeValue2 = 0;
    pTitle->cursor = 0;
    pTitle->add = 0;
    pTitle->kido = 0;
    pTitle->blinkCounter = 0;
    pTitle->subRoutine0 = 0;
    pTitle->nextSubRoutine = 0;
    pTitle->subPhase = 0;
    pTitle->subRoutine3 = 0;
    pTitle->slideShade = 0;
    pTitle->slideShade2 = 0;
    pTitle->tileKido = 0;
    pTitle->bgCount = -1;
    pTitle->mainRoutine++;
    bgSetMode(0, 0);
    clearFadeSlot(0);
}
