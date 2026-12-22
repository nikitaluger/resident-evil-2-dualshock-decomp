void DrawSync(s32);
s32 CdRead(s32, s32, s32, void *);
s32 setFadeMode(s32, s32, s32, s32);
s32 isFadeDone(s32);
s32 TaskSleep(s32);
s32 stageSoundEffect(s32, s32);
void initMapScreenSprtBlocks(void);
void mapScreenDrawRooms(void);
void mapScreenDrawGrid(void);
void LoadImage(s16 *, s32);

/* Map-screen status block (gStatus). */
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
} MapScreenStatus;

extern MapScreenStatus gStatus;
extern u8 gMapStageLoadTbl[];
extern u8 D_800A9414[];
extern u8 D_800A9418[];
extern u8 D_800A941A[];
extern u8 D_800A941B[];
extern u32 cdMsgMapFile;
extern u16 gMapSectionSectorLo;
extern u8 gMapSectionSectorHi;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
extern u8 gMapId;

/**
 * Opens and runs the map screen. It resets the map-screen status, picks the
 * layout for the current map, computes the CD position of the MAP FILE
 * section, reads it into 0x801A0000, uploads the image, then draws the rooms
 * each frame until the screen is closed, returning the map-open sound effect.
 */
s32 mapScreenRun(void) {
    s16 imageRect[4];
    s32 tblOfs;
    s32 filePos;
    MapScreenStatus *status;
    u8 mapId;

    status = &gStatus;
    status->m00 = 1;
    status->m01 = 2;
    status->m29 = 1;
    status->m58 = 0;
    status->m5A = 0;
    status->m28 = 0xA;
    mapId = gMapId;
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
    filePos = (gMapSectionSectorHi << 0x10) + gMapSectionSectorLo;
    tblOfs = *(u16 *)(&gMapStageLoadTbl[status->m1A * 8]) * 8;
    Cd_file_no = 0xAB;
    Cd_Fsector = filePos;
    Cd_Fsize = *(s32 *)(&D_800A9414[tblOfs]);
    Cd_Fsum = *(u8 *)(&D_800A941B[tblOfs]);
    Cd_Fsector = filePos + ((*(u8 *)(&D_800A941A[tblOfs]) << 0x10) + *(u16 *)(&D_800A9418[tblOfs]));
    CdRead(0xAB, 0x801A0000, 2, &cdMsgMapFile);
    imageRect[0] = 0x1C0;
    imageRect[1] = 0x100;
    imageRect[2] = 0x40;
    imageRect[3] = 0x100;
    LoadImage(imageRect, 0x801A0000);
    DrawSync(0);
    initMapScreenSprtBlocks();
    setFadeMode(0x200, -0x1800, 7, 1);
    do {
        TaskSleep(1);
        mapScreenDrawRooms();
        mapScreenDrawGrid();
    } while (isFadeDone(0) == 0);
    return stageSoundEffect(0x04090000, 0);
}
