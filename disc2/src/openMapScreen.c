/* identical to func_8006F6A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void prepareSpritePrimitive(s32);
s32 cdReadSectors(s32, s32, s32, void *);
s32 fadeSet(s32, s32, s32, s32);
s32 fadeGetStatus(s32);
s32 taskSleep(s32);
s32 soundEffect(s32, s32);
void initMapScreenPrims(void);
void drawMapRoomHighlight(void);
void drawMapScreenGrid(void);
void setupGpuPrimitive(s16 *, s32);

typedef struct {
    s8 m00;
    s8 m01;
    char pad02[0x18];
    u8 m1A;
    char pad1B[0xD];
    s8 m28;
    s8 m29;
    char pad2A[0x2E];
    s16 m58;
    s16 m5A;
} D5BF0_t;

extern D5BF0_t g_statusScreenWork;
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u32 D_80011C88;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern u8 D_800D69AA;

/**
 * Opens the map screen for the currently selected floor: fills in the file-screen status block,
 * computes the map file position from the map page tables, loads two sectors of map data, sets up its
 * drawing primitives and fades in while drawing the room highlight. Returns the map-open sound
 * effect's result.
 */
s32 openMapScreen(void) {
    s16 viewRect[4];
    s32 entryOffset;
    s32 fileBase;
    D5BF0_t *status;
    u8 mapId;

    status = &g_statusScreenWork;
    status->m00 = 1;
    status->m01 = 2;
    status->m29 = 1;
    status->m58 = 0;
    status->m5A = 0;
    status->m28 = 0xA;
    mapId = D_800D69AA;
    if (mapId < 5) {
        switch (mapId) {
        case 0:
            status->m1A = 5;
            break;
        case 1:
            status->m1A = 3;
            break;
        case 2:
            status->m1A = 5;
            break;
        case 3:
            status->m1A = 0x10;
            break;
        case 4:
            status->m1A = 3;
            break;
        }
    }
    fileBase = (D_80098DBA << 0x10) + D_80098DB8;
    entryOffset = *(u16 *)(&D_800AA9FA[status->m1A * 8]) * 8;
    gCdReadFileNo = 0xAB;
    gCdReadPos = fileBase;
    gCdReadSize = *(s32 *)(&D_800A93D0[entryOffset]);
    gCdReadCheck = *(u8 *)(&D_800A93D7[entryOffset]);
    gCdReadPos = fileBase + ((*(u8 *)(&D_800A93D6[entryOffset]) << 0x10) + *(u16 *)(&D_800A93D4[entryOffset]));
    cdReadSectors(0xAB, 0x801A0000, 2, &D_80011C88);
    viewRect[0] = 0x1C0;
    viewRect[1] = 0x100;
    viewRect[2] = 0x40;
    viewRect[3] = 0x100;
    setupGpuPrimitive(viewRect, 0x801A0000);
    prepareSpritePrimitive(0);
    initMapScreenPrims();
    fadeSet(0x200, -0x1800, 7, 1);
    do {
        taskSleep(1);
        drawMapRoomHighlight();
        drawMapScreenGrid();
    } while (fadeGetStatus(0) == 0);
    return soundEffect(0x04090000, 0);
}
