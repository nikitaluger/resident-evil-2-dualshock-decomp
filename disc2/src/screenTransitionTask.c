/* identical to screenTransitionTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void allocTexDisplayBuffers();
void initSoundSystem();
void clearImageRectBlack();
void setSemiTrans();
void setTile();
void mdecInitOrRestart();
s32 cdReadSectors();
s32 bgSetMode();
s32 taskLoadChain();
s32 startTaskSlot();
s32 taskSleep();
s32 applySoundOutputMode();
s32 loadTimImage();
s32 initGteRegisters();
s32 setDisplayMask();
s32 padSetCurrentMainMode();
extern char D_80010A08[];
extern char gFadeOverlayTileBuf[];
extern char gPauseOverlayTiles[];
extern s32 gRandSeed;
extern s8 sCdVolumeHalfFlag;
extern s32 gSysFlag;
extern s8 D_800CFB3D;
extern s16 gSpriteTexPage;
extern char dispEnvTable[];
extern u8 g_screenTransitionPhase[];
extern s32 screenTransitionFadeTask;

/**
 * Screen-transition task: resets the four fade work entries and their sprite tiles, starts the
 * fade-out/load/fade-in callback and waits for the fade-out to finish, then loads the next screen's
 * data from the CD, resets the display state and raises gSysFlag bit 2 (which titleInit reads).
 */
void screenTransitionTask(void) {
char * __repair_loop_constant;

    char *tilePtr;
    char *workPtr;
    char *sprPtr;
    char *colorPtr;
    s32 var_s2;
    s32 i;
    s32 fieldOff;
    s32 tileOff;
    s32 entry;
    s32 entryOff;
    s32 workOff;
    void *tile;
    void *tile2;
    void *field;
    char *colorBase;
    s32 rowOff;

    initSoundSystem();
    __repair_loop_constant = dispEnvTable;
entry = 0;
    initGteRegisters();
    clearImageRectBlack(0, 0, 0x400, 0x200);
    setDisplayMask(1);
    bgSetMode(2, 0);
    workPtr = dispEnvTable;
    workOff = 0x13C;
    entryOff = 0;
    do {
        i = 0;
        tilePtr = __repair_loop_constant + workOff;
        sprPtr = workPtr;
        tileOff = 0xC;
        fieldOff = entryOff;
loop_2:
        tile = tilePtr + tileOff;
        field = __repair_loop_constant + fieldOff;
        *(s16 *)((s8 *)field + 0x150) = 0;
        *(s16 *)((s8 *)field + 0x154) = 0x140;
        *(s16 *)((s8 *)field + 0x152) = 0;
        *(s16 *)((s8 *)field + 0x156) = 0xF0;
        setTile(tile);
        setSemiTrans(tile, 1);
        *(s8 *)((s8 *)sprPtr + 0x14C) = 0;
        *(s8 *)((s8 *)sprPtr + 0x14D) = 0;
        *(s8 *)((s8 *)sprPtr + 0x14E) = 0;
        sprPtr += 0x10;
        tileOff += 0x10;
        i += 1;
        fieldOff += 0x10;
        var_s2 = (i < 2);
        if (var_s2) {
            goto loop_2;
        }
        workPtr += 0x4C;
        workOff += 0x4C;
        entry += 1;
        entryOff += 0x4C;
    } while (entry < 4);
    taskSleep(1);
    g_screenTransitionPhase[0] = 0;
    startTaskSlot(1, &screenTransitionFadeTask);
    if (g_screenTransitionPhase[0] == 0) {
        do {
            taskSleep(1);
        } while (g_screenTransitionPhase[0] == 0);
    }
    entry = 0;
    allocTexDisplayBuffers();
    mdecInitOrRestart(0);
    colorBase = gFadeOverlayTileBuf;
    do {
        i = 0;
        rowOff = entry << 5;
        colorPtr = colorBase;
loop_8:
        tile2 = (void *)rowOff;
        tile2 += (s32)colorPtr;
        setTile(tile2);
        setSemiTrans(tile2, 1);
        i += 1;
        colorPtr += 0x10;
        if (i < 2) {
            goto loop_8;
        }
        tile2 = (void *)(entry << 4);
        var_s2 = (s32)gPauseOverlayTiles;
        tile2 += var_s2;
        setTile(tile2);
        setSemiTrans(tile2, 1);
        entry += 1;
    } while (entry < 2);
    cdReadSectors(0xE1, 0x8011A000, 1, D_80010A08);
    gSpriteTexPage = 0x1C;
    loadTimImage(0x8011A000);
    D_800CFB3D = 0;
    sCdVolumeHalfFlag = 0;
    applySoundOutputMode(0);
    padSetCurrentMainMode(0, 1, 2);
    gRandSeed = 0xD2706CA4;
    gSysFlag |= 2;
    taskLoadChain(0);
}
