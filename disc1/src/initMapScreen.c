void DrawSync(s32);
s32 CdRead(s32, s32, s32, void *);
s32 setFadeMode(s32, s32, s32, s32);
s32 func_8002C350(s32);
s32 TaskSleep(s32);
s32 stageSoundEffect(s32, s32);
void initMapScreenSprtBlocks(void);
void func_8006E120(void);
s8 getRoomBgmId(s16, s16);
void mapScreenDrawGrid(void);
void LoadImage(s16 *, s32);
extern u8 D_800AAA3E[];
extern u8 D_800A9414[];
extern u8 D_800A9418[];
extern u8 D_800A941A[];
extern u8 D_800A941B[];
extern u32 cdMsgMapFile;
extern u16 D_80098E00;
extern u8 D_80098E02;
extern s16 Save_stage_no;
extern s16 Room_no;
extern s32 D_800D5308;
extern s32 D_800D5314;
extern s16 D_800D531C;
extern u8 D_800D531E;
extern s8 gStatus;
extern s8 gStatus_Sub_rtn0;
extern s8 D_800D5C0A;
extern s16 D_800D5C48;
extern s16 D_800D5C4A;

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
    gStatus_Sub_rtn0 = 2;
    bgmId = getRoomBgmId(Save_stage_no, Room_no);
    D_800D5C0A = bgmId;
    mapBase = (D_80098E02 << 0x10) + D_80098E00;
    entryOfs = *(u16 *)(&D_800AAA3E[(bgmId & 0xFF) * 8]) * 8;
    D_800D531C = 0xAB;
    D_800D5314 = mapBase;
    D_800D5308 = *(s32 *)(&D_800A9414[entryOfs]);
    D_800D531E = *(u8 *)(&D_800A941B[entryOfs]);
    D_800D5314 = mapBase + ((*(u8 *)(&D_800A941A[entryOfs]) << 0x10) + *(u16 *)(&D_800A9418[entryOfs]));
    CdRead(0xAB, 0x801A0000, 2, &cdMsgMapFile);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    LoadImage((s16 *) &rect, 0x801A0000);
    DrawSync(0);
    D_800D5C48 = 0;
    D_800D5C4A = 0;
    initMapScreenSprtBlocks();
    setFadeMode(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        func_8006E120();
        mapScreenDrawGrid();
    } while (func_8002C350(0) == 0);
    stageSoundEffect(0x04090000, 0);
}
