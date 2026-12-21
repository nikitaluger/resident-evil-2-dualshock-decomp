extern s8 gMainVloop[];
extern u32 gSystemFlg[];
extern u8 D_800CFB99[];
extern s16 D_800D4B86;
extern s16 gTimVramXCursor;
extern s8 gBgLoadActive;
extern u8 gTitleMainRoutine[];
extern s8 gTitleSubRoutine0;
extern s8 gTitleNextSubRoutine;
extern s8 gTitleSubPhase;
extern s8 gTitleSubRoutine3;
extern s8 gTitleCursor;
extern s8 gTitleBlinkCounter;
extern s8 gTitleBlinkStep;
extern s8 gTitleSlideShade;
extern s8 gTitleSlideShade2;
extern s16 gTitleKido;
extern s16 gTitleAdd;
extern s16 gTitleTileKido;
extern s16 gTitleBgY;
extern s32 gTitleBgCount;
extern s16 gTitleFadeValue;
extern s16 gTitleFadeStep;
extern s16 gTitleFadeValue2;
extern char D_80190004[];
extern char D_80190010[];
extern void loadCoreSoundVab(s32, s32, void *);
extern void CdRead(s32, s32, s32, void *);
extern void Mapping_tim(s32);
extern void setFadeMode(s32, s32, s32, s32);
extern void setFadeEntry(s32, s32, s32, s32);
extern void initTitleSprites(void);
extern void bgSetMode(s32, s32, u8);
extern void clearFadeSlot(s32);
/**
 * Initialises the title-screen work state: reads the current background mode, resets the title
 * sub-routine/phase counters, sprite and fade parameters, loads the title sound bank plus the two
 * title TIM archives from the CD, and configures the background and sprite layers.
 */
void initTitleWork(void) {
    s32 bgMode;
    gMainVloop[0] = 0;
    gSystemFlg[0] |= 0x01000000;
    loadCoreSoundVab(0x14, 0, gSystemFlg);
    CdRead(0xA5, 0x8011A000, 0, D_80190004);
    gTimVramXCursor = 0x1C0B;
    Mapping_tim(0x8011A000);
    gBgLoadActive = 1;
    setFadeMode(0x203, 0, 7, 0);
    setFadeEntry(3, 0x7C00, 0, 0);
    CdRead(0xA4, 0x80198000, 0, D_80190010);
    initTitleSprites();
    gTitleKido = 0xF8;
    gTitleBlinkStep = 2;
    gTitleBgY = 0xF0;
    gTitleFadeValue = 0;
    gTitleFadeStep = 0;
    gTitleFadeValue2 = 0;
    gTitleCursor = 0;
    gTitleAdd = 0;
    gTitleBlinkCounter = 0;
    gTitleSubRoutine0 = 0;
    gTitleNextSubRoutine = 0;
    gTitleSubPhase = 0;
    gTitleSubRoutine3 = 0;
    gTitleSlideShade = 0;
    gTitleSlideShade2 = 0;
    gTitleTileKido = 0;
    gTitleBgCount = -1;
    gTitleMainRoutine[0] += 1;
    bgMode = D_800CFB99[0];
    D_800D4B86 = (s16)bgMode;
    bgSetMode(0, 0, bgMode);
    clearFadeSlot(0);
    clearFadeSlot(1);
    clearFadeSlot(2);
    setFadeMode(0x203, 0, 7, 0);
    setFadeEntry(3, 0x7C00, 0, 0);
}
