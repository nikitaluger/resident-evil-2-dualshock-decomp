void prepareSpritePrimitive(s32);
s32 cdReadSectors(s32, s32, s32, void *);
s32 fadeSet(s32, s32, s32, s32);
s32 fadeGetStatus(s32);
s32 taskSleep(s32);
s32 soundEffect(s32, s32);
void initMapScreenPrims(void);
void drawMapScreen(void);
s8 getMapPageForRoom(s16, s16);
void drawMapScreenGrid(void);
void setupGpuPrimitive(s16 *, s32);
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u32 D_80011C88;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s16 gStageNo;
extern s16 gRoomNo;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern s8 g_statusScreenWork;
extern s8 gItemGetSequenceStep;
extern s8 D_800D5BC2;
extern s16 D_800D5C00;
extern s16 D_800D5C02;

/**
 * Loads the map page for the current room and shows the map screen while the
 * fade runs, then plays the map sound effect.  It fills in the file-screen
 * status, points the CD read at the map file entry, reads two sectors of map
 * data, sets up the map drawing primitives and draws the map during the fade.
 */
void initMapScreen(void) {
    RectS16 rect;
    s32 entryOffset;
    s32 fileBase;
    s8 mapPage;

    g_statusScreenWork = 1;
    gItemGetSequenceStep = 2;
    mapPage = getMapPageForRoom(gStageNo, gRoomNo);
    D_800D5BC2 = mapPage;
    fileBase = (D_80098DBA << 0x10) + D_80098DB8;
    entryOffset = *(u16 *)(&D_800AA9FA[(mapPage & 0xFF) * 8]) * 8;
    gCdReadFileNo = 0xAB;
    gCdReadPos = fileBase;
    gCdReadSize = *(s32 *)(&D_800A93D0[entryOffset]);
    gCdReadCheck = *(u8 *)(&D_800A93D7[entryOffset]);
    gCdReadPos = fileBase + ((*(u8 *)(&D_800A93D6[entryOffset]) << 0x10) + *(u16 *)(&D_800A93D4[entryOffset]));
    cdReadSectors(0xAB, 0x801A0000, 2, &D_80011C88);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    setupGpuPrimitive((s16 *) &rect, 0x801A0000);
    prepareSpritePrimitive(0);
    D_800D5C00 = 0;
    D_800D5C02 = 0;
    initMapScreenPrims();
    fadeSet(0x200, -0x1800, 7, 1);
    do {
        taskSleep(1);
        drawMapScreen();
        drawMapScreenGrid();
    } while (fadeGetStatus(0) == 0);
    soundEffect(0x04090000, 0);
}
