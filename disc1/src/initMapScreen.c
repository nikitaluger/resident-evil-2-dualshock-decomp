void DrawSync(s32);
s32 CdRead(s32, s32, s32, void *);
s32 setFadeMode(s32, s32, s32, s32);
s32 isFadeDone(s32);
s32 TaskSleep(s32);
s32 stageSoundEffect(s32, s32);
void initMapScreenSprtBlocks(void);
void mapScreenDrawMap(void);
s8 getRoomBgmId(s16, s16);
void mapScreenDrawGrid(void);
void LoadImage(s16 *, s32);
extern u8 gMapStageLoadTbl[];
extern u8 D_800A9414[];
extern u8 D_800A9418[];
extern u8 D_800A941A[];
extern u8 D_800A941B[];
extern u32 cdMsgMapFile;
extern u16 gMapSectionSectorLo;
extern u8 gMapSectionSectorHi;
extern s16 Save_stage_no;
extern s16 Room_no;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern s8 gStatus;
extern s8 gStatusSubRoutine;
extern s8 gStatusMapNo;
extern s16 gMapOffsetX;
extern s16 gMapOffsetY;

/**
 * Initializes the map screen. It selects the current room's BGM, copies the map display parameters,
 * reads the map file into a work buffer with CdRead and uploads its texture with LoadImage, then sets
 * up the sprite blocks and waits until the map has finished loading before playing the map BGM.
 */
void initMapScreen(void) {
    struct { s16 x; s16 y; s16 w; s16 h; } rect;
    s32 entryOfs;
    s32 mapBase;
    s8 bgmId;

    gStatus = 1;
    gStatusSubRoutine = 2;
    bgmId = getRoomBgmId(Save_stage_no, Room_no);
    gStatusMapNo = bgmId;
    mapBase = (gMapSectionSectorHi << 0x10) + gMapSectionSectorLo;
    entryOfs = *(u16 *)(&gMapStageLoadTbl[(bgmId & 0xFF) * 8]) * 8;
    Cd_file_no = 0xAB;
    Cd_Fsector = mapBase;
    Cd_Fsize = *(s32 *)(&D_800A9414[entryOfs]);
    Cd_Fsum = *(u8 *)(&D_800A941B[entryOfs]);
    Cd_Fsector = mapBase + ((*(u8 *)(&D_800A941A[entryOfs]) << 0x10) + *(u16 *)(&D_800A9418[entryOfs]));
    CdRead(0xAB, 0x801A0000, 2, &cdMsgMapFile);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    LoadImage((s16 *) &rect, 0x801A0000);
    DrawSync(0);
    gMapOffsetX = 0;
    gMapOffsetY = 0;
    initMapScreenSprtBlocks();
    setFadeMode(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        mapScreenDrawMap();
        mapScreenDrawGrid();
    } while (isFadeDone(0) == 0);
    stageSoundEffect(0x04090000, 0);
}
