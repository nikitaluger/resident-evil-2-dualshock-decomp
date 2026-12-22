/* identical to func_801932D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void cdReadSectors(s32, s32, s32, void *);
void bgSetMode(s32, s32);
void fadeSet(s32, s32, s32, s32);
void fadeAdjust(s32, s32, s32, s32);
void stopFade(s32);
void loadSeCoreVab(s32, s32);
void loadTimImage(s32);
void initTitleLogoPrim(void);
extern s32 gSysFlag;
extern s16 gSpriteTexPage;
extern s8 gStatusScreenBgFlag;
extern s8 gSelectScreenFlag;
extern u8 titleCdReadArgTable[];
extern u8 D_8019008C[];
extern u8 D_80190098[];
extern u8 D_801900A4[];
extern u8 titleWork[];

/**
 * Initialises the title screen: selects the sound bank and loads the title TIM and logo data from CD,
 * sets up the fade and background mode, and resets the title work fields before advancing to the next
 * title state.
 */
void enterTitleScreen(void) {
    u8 *pTitle = titleWork;

    gStatusScreenBgFlag = 0;
    if (gSysFlag & 1) {
        loadSeCoreVab(0x13, 0);
        cdReadSectors(0xE7, 0x8011A000, 0, titleCdReadArgTable);
    } else {
        loadSeCoreVab(0x12, 0);
        cdReadSectors(0xD1, 0x8011A000, 0, D_8019008C);
    }
    gSpriteTexPage = 0x1C0B;
    loadTimImage(0x8011A000);
    gSelectScreenFlag = 1;
    fadeSet(0x203, 0, 7, 0);
    fadeAdjust(3, 0x7C00, 0, 0);
    if (gSysFlag & 1) {
        cdReadSectors(0xE4, 0x80198000, 0, D_80190098);
    } else {
        cdReadSectors(0xE3, 0x80198000, 0, D_801900A4);
    }
    initTitleLogoPrim();
    pTitle[9] = 2;
    *(s16 *)(pTitle + 0x18) = 0xF0;
    *(s16 *)(pTitle + 0x3C) = 0;
    *(s16 *)(pTitle + 0x3E) = 0;
    *(s16 *)(pTitle + 0x40) = 0;
    pTitle[7] = 0;
    *(s16 *)(pTitle + 0x14) = 0;
    *(s16 *)(pTitle + 0x12) = 0;
    pTitle[8] = 0;
    pTitle[1] = 0;
    pTitle[2] = 0;
    pTitle[3] = 0;
    pTitle[4] = 0;
    pTitle[11] = 0;
    pTitle[12] = 0;
    *(s16 *)(pTitle + 0x16) = 0;
    *(s32 *)(pTitle + 0x1C) = -1;
    pTitle[0]++;
    bgSetMode(0, 0);
    stopFade(0);
}
