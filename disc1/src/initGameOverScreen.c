void setPrimSemiTrans(void *arg0, s32 arg1);
void initSprtFlatPrim(void *arg0);
void copyTitleDataToWork(void);
s32 bgSetMode(s32 arg0, s32 arg1, s32 *arg2);
s32 setFadeMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 setFadeEntry(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setGeomOffset(s32 arg0, s32 arg1);
void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 initTitleSprites(void);
extern u8 gSoundOutputMode;
extern s32 gSystemFlg;
extern s32 gEventFlags;
extern s8 gMainVloop;
extern s8 gBgLoadActive;
extern s32 gTitleTilePrims;
extern u8 gTitleMainRoutine;
extern s8 gTitleSubRoutine0;
extern s8 gTitleNextSubRoutine;
extern s8 gTitleSubPhase;
extern s8 gTitleSubRoutine3;
extern s8 D_80197005;
extern s8 D_80197006;
extern s8 gTitleCursor;
extern s8 gTitleBlinkCounter;
extern s8 gTitleBlinkStep;
extern s8 D_8019700D;
extern s8 D_8019700E;
extern s16 gTitleTimer;
extern s16 gTitleKido;
extern s16 gTitleAdd;
extern s16 gTitleTileKido;
extern s16 gTitleBgY;
extern s32 gTitleBgCount;
extern s16 gTitleFadeValue;
extern s16 gTitleFadeStep;
extern s16 gTitleFadeValue2;

/**
 * Initializes the game-over screen state, sets up background/fade parameters for the current mode,
 * resets screen work fields, initializes sprite entries, and enables the next display step.
 */
void initGameOverScreen(void) {
    s32 *pFlags;
    u8 *state;
    u8 *sprBase;
    u8 *spr;
    u8 *entry;
    u32 col;
    u32 row;
    u32 rowOffset;

    setGeomOffset(0xA0, 0x78);
    gBgLoadActive = 1;
    gTitleBgY = -0x2E;
    gTitleBgCount = -1;
    gMainVloop = 0;
    D_80197006 = 0;
    gTitleCursor = 0;
    gTitleBlinkCounter = 0;
    gTitleBlinkStep = 1;
    gTitleSubRoutine0 = 0;
    gTitleNextSubRoutine = 0;
    gTitleSubPhase = 0;
    gTitleSubRoutine3 = 0;
    D_80197005 = 0;
    gTitleTimer = 0;
    D_8019700D = 0;
    D_8019700E = 0;
    gTitleTileKido = 0;
    gTitleFadeValue = 0;
    gTitleFadeStep = 0x20;
    gTitleFadeValue2 = 0;
    pFlags = &gSystemFlg;
    state = &gTitleMainRoutine;
    if ((*pFlags) & 2) {
        (*pFlags) &= ~2;
        bgSetMode(2, 0, pFlags);
        copyTitleDataToWork();
        setFadeMode(0x100, 0, 7, 1);
        setFadeEntry(0, 0x7F80, 0, 0);
        gTitleBgY = 0xF0;
        gTitleSubRoutine0 = 6;
    } else {
        bgSetMode(0, 0, pFlags);
        copyTitleDataToWork();
        setFadeMode(0x200, 0, 7, 1);
        setFadeEntry(0, 0x7C00, 0, 0);
        gTitleAdd = -0x400;
        gTitleKido = 0x7C00;
        gTitleSubRoutine0 = 1;
    }
    row = 0;
    sprBase = (u8 *)&gTitleTilePrims;
    do {
        col = 0;
        rowOffset = row << 5;
        spr = sprBase;
        do {
            entry = (u8 *)rowOffset;
            entry += (s32)spr;
            initSprtFlatPrim(entry);
            setPrimSemiTrans(entry, 1);
            col += 1;
            spr += 0x10;
        } while (col < 2);
        row += 1;
    } while (row < 2);
    initDrawModePrim(state + 0x20, 0, 0, 0xC8, 0);
    initDrawModePrim(state + 0x2C, 0, 0, 0xC8, 0);
    initTitleSprites();
    *state += 1;
    if (gSoundOutputMode & 0x20) {
        gEventFlags |= ~0x20FF;
    } else {
        gEventFlags &= 0x2001;
    }
}
