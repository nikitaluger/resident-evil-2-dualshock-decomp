extern s8 gStatusScreenBgFlag[];
extern u32 gSysFlag[];
extern u8 D_800CFB51[];
extern s16 D_800D4B3E;
extern s16 gSpriteTexPage;
extern s8 D_800DFD0F;
extern u8 titleWork[];
extern s8 g_titleFadeFlag;
extern s8 g_titleFadeState;
extern s8 g_titleState;
extern s8 D_8019701C;
extern s8 g_titleSelect;
extern s8 D_80197020;
extern s8 D_80197021;
extern s8 g_titleLogoColorA;
extern s8 g_titleLogoColorB;
extern s16 g_titleFadeLevel;
extern s16 g_titleFadeStep;
extern s16 g_titleTileBrightness;
extern s16 g_titleFadeTimer;
extern s32 g_titleFadeFrames;
extern s16 D_80197054;
extern s16 D_80197056;
extern s16 D_80197058;
extern char diedemoFile00[];
extern char diedemoFile01[];
extern void loadSeCoreVab(s32, s32, void *);
extern void cdReadSectors(s32, s32, s32, void *);
extern void loadTimImage(s32);
extern void fadeSet(s32, s32, s32, s32);
extern void fadeAdjust(s32, s32, s32, s32);
extern void initTitleLogoPrim(void);
extern void bgSetMode(s32, s32, u8);
extern void stopFade(s32);

/**
 * Initializes the title screen: loads the SE core bank and the two title
 * resource files (diedemoFile00/diedemoFile01 name the TIM data), loads the first
 * TIM image, sets up the fade for the title background and logo, and resets
 * the title work state (fade level/step/flags, logo colors, counters).
 * Finally it switches the background to the mode stored in D_800CFB51 and
 * re-applies the title fade.
 */
void titleScreenInit(void) {
    s32 bgMode;

    gStatusScreenBgFlag[0] = 0;
    gSysFlag[0] |= 0x01000000;
    loadSeCoreVab(0x14, 0, gSysFlag);
    cdReadSectors(0xA5, 0x8011A000, 0, diedemoFile00);
    gSpriteTexPage = 0x1C0B;
    loadTimImage(0x8011A000);
    D_800DFD0F = 1;
    fadeSet(0x203, 0, 7, 0);
    fadeAdjust(3, 0x7C00, 0, 0);
    cdReadSectors(0xA4, 0x80198000, 0, diedemoFile01);
    initTitleLogoPrim();
    /* Reset the title logo fade and animation work. */
    g_titleFadeLevel = 0xF8;
    D_80197021 = 2;
    g_titleFadeTimer = 0xF0;
    D_80197054 = 0;
    D_80197056 = 0;
    D_80197058 = 0;
    g_titleSelect = 0;
    g_titleFadeStep = 0;
    D_80197020 = 0;
    g_titleFadeFlag = 0;
    g_titleFadeState = 0;
    g_titleState = 0;
    D_8019701C = 0;
    g_titleLogoColorA = 0;
    g_titleLogoColorB = 0;
    g_titleTileBrightness = 0;
    g_titleFadeFrames = -1;
    titleWork[0] += 1;
    bgMode = D_800CFB51[0];
    D_800D4B3E = (s16)bgMode;
    bgSetMode(0, 0, bgMode);
    stopFade(0);
    stopFade(1);
    stopFade(2);
    fadeSet(0x203, 0, 7, 0);
    fadeAdjust(3, 0x7C00, 0, 0);
}
