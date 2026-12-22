/* identical to func_80191B44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void setSemiTrans(void *arg0, s32 arg1);
void setTile(void *arg0);
void copyTitleAssets(void);
s32 bgSetMode(s32 arg0, s32 arg1, s32 *arg2);
s32 fadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fadeAdjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setGeomOffset(s32 arg0, s32 arg1);
void setDrawMode(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 initTitleLogoPrim(void);
extern u8 sCdVolumeHalfFlag;
extern s32 gSysFlag;
extern s32 gItemHaveFlags;
extern s8 gStatusScreenBgFlag;
extern s8 gSelectScreenFlag;
extern s32 g_titleTilePrims;
extern u8 titleWork;
extern s8 gTitleRoutineIndex;
extern s8 g_titleFadeState;
extern s8 g_titleState;
extern s8 D_8019701C;
extern s8 D_8019701D;
extern s8 D_8019701E;
extern s8 g_titleSelect;
extern s8 gTitleAnimCounter;
extern s8 gTitleAnimStep;
extern s8 D_80197025;
extern s8 D_80197026;
extern s16 gTitleTimer;
extern s16 g_titleFadeLevel;
extern s16 g_titleFadeStep;
extern s16 g_titleTileBrightness;
extern s16 g_titleFadeTimer;
extern s32 g_titleFadeFrames;
extern s16 D_80197054;
extern s16 D_80197056;
extern s16 D_80197058;

/**
 * Initialises the title screen: sets the GTE screen offset, clears the title work state, and
 * configures the background and fade for one of two modes depending on gSysFlag. It then builds four
 * semi-transparent sprite tiles and the title sprite table, advances the title state and masks the
 * render flags.
 */
void titleInit(void) {
    s32 *sysFlagPtr;
    u8 *titlePtr;
    u8 *tileBase;
    u8 *tilePtr;
    u8 *tileAddr;
    u32 col;
    u32 row;
    u32 rowOffset;

    setGeomOffset(0xA0, 0x78);
    gSelectScreenFlag = 1;
    g_titleFadeTimer = -0x2E;
    g_titleFadeFrames = -1;
    gStatusScreenBgFlag = 0;
    D_8019701E = 0;
    g_titleSelect = 0;
    gTitleAnimCounter = 0;
    gTitleAnimStep = 1;
    gTitleRoutineIndex = 0;
    g_titleFadeState = 0;
    g_titleState = 0;
    D_8019701C = 0;
    D_8019701D = 0;
    gTitleTimer = 0;
    D_80197025 = 0;
    D_80197026 = 0;
    g_titleTileBrightness = 0;
    D_80197054 = 0;
    D_80197056 = 0x20;
    D_80197058 = 0;
    sysFlagPtr = &gSysFlag;
    titlePtr = &titleWork;
    if ((*sysFlagPtr) & 2) {
        (*sysFlagPtr) &= ~2;
        bgSetMode(2, 0, sysFlagPtr);
        copyTitleAssets();
        fadeSet(0x100, 0, 7, 1);
        fadeAdjust(0, 0x7F80, 0, 0);
        g_titleFadeTimer = 0xF0;
        gTitleRoutineIndex = 6;
    } else {
        bgSetMode(0, 0, sysFlagPtr);
        copyTitleAssets();
        fadeSet(0x200, 0, 7, 1);
        fadeAdjust(0, 0x7C00, 0, 0);
        g_titleFadeStep = -0x400;
        g_titleFadeLevel = 0x7C00;
        gTitleRoutineIndex = 1;
    }
    row = 0;
    tileBase = (u8 *)&g_titleTilePrims;
    do {
        col = 0;
        rowOffset = row << 5;
        tilePtr = tileBase;
        do {
            tileAddr = (u8 *)rowOffset;
            tileAddr += (s32)tilePtr;
            setTile(tileAddr);
            setSemiTrans(tileAddr, 1);
            col += 1;
            tilePtr += 0x10;
        } while (col < 2);
        row += 1;
    } while (row < 2);
    setDrawMode(titlePtr + 0x20, 0, 0, 0xC8, 0);
    setDrawMode(titlePtr + 0x2C, 0, 0, 0xC8, 0);
    initTitleLogoPrim();
    *titlePtr += 1;
    if (sCdVolumeHalfFlag & 0x20) {
        gItemHaveFlags |= ~0x20FF;
    } else {
        gItemHaveFlags &= 0x2001;
    }
}
