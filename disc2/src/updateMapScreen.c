/* identical to func_8006D650 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag(s32 arg0, u32 arg1);
void soundEffect(s32 arg0, s32 arg1);
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void setupGpuPrimitive(s16 *arg0, s32 arg1);
void prepareSpritePrimitive(s32 arg0);
void initMapScreenPrims(void);
void drawMapScreen(void);
s32 getMapPageForRoom(u32 arg0, u32 room);
void drawMapScreenGrid(void);
extern u8 g_statusScreenWork;
extern u8 fileScreenStep;
extern u8 D_800D5BBE;
extern u8 gGpuWork[];
extern s32 gSysFlag[];
extern u8 g_mapUpFloorTable[];
extern u8 g_mapDownFloorTable[];
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u8 D_800D48C0;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
extern u8 D_80011C88[];
extern s16 gStageNo;
extern s16 gRoomNo;

/**
 * Updates the map screen: handles floor selection and exit input, or loads the selected floor map
 * image and initializes its drawing primitives.
 */
void updateMapScreen(void) {
    u8 *statusWork;
    u8 *gameWork;
    s32 *systemWork;
    u8 prevMapNo;
    u8 mapNo;
    s32 fileBase;
    s32 fileBaseReload;
    s32 entryOffset;
    s32 entryOffsetReload;
    s32 temp_v0;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    statusWork = &g_statusScreenWork;
    gameWork = gGpuWork;
    D_800D5BBE = 0;
    switch (fileScreenStep) {
    case 0:
        mapNo = getMapPageForRoom(gStageNo, gRoomNo);
        *(statusWork + 0x1A) = mapNo;
        entryOffset = *(u16 *)(D_800AA9FA + (*(statusWork + 0x1A) << 3)) * 8;
        fileBase = (D_80098DBA << 0x10) + D_80098DB8;
        gCdReadFileNo = 0xAB;
        gCdReadPos = fileBase;
        gCdReadSize = *(s32 *)(D_800A93D0 + entryOffset);
        gCdReadCheck = *(D_800A93D7 + entryOffset);
        gCdReadPos = fileBase + ((*(D_800A93D6 + entryOffset) << 0x10) + *(u16 *)(D_800A93D4 + entryOffset));
        cdReadSectors(0xAB, (u32 *)0x801A0000, 2, D_80011C88);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        setupGpuPrimitive(&sp, 0x801A0000);
        prepareSpritePrimitive(0);
        *(statusWork + 2) = 1;
        *(statusWork + 3) = 0;
        *(s16 *)(statusWork + 0x58) = 0;
        *(s16 *)(statusWork + 0x5A) = 0;
        initMapScreenPrims();
        break;
    case 1:
        if ((*(statusWork + 3))++ >= 0xD) {
            *(statusWork + 2) = 3;
            *(statusWork + 3) = 0;
            soundEffect(0x04090000, 0);
        }
        *(u16 *)(statusWork + 0x3C) -= 0x16;
        *(u16 *)(statusWork + 0x46) -= 0x13;
        *(u16 *)(statusWork + 0x34) += 0x15;
        *(u16 *)(statusWork + 0x3A) += 0x15;
        break;
    case 2:
        if ((*(statusWork + 3))++ >= 0xD) {
            *(statusWork + 1) = 2;
            *(statusWork + 2) = 0;
            *(statusWork + 3) = 0;
        }
        *(u16 *)(statusWork + 0x3C) += 0x16;
        *(u16 *)(statusWork + 0x46) += 0x13;
        *(u16 *)(statusWork + 0x34) -= 0x15;
        *(u16 *)(statusWork + 0x3A) -= 0x15;
        break;
    case 3:
        prevMapNo = *(statusWork + 0x1A);
        if (*(statusWork + 0x29) != 0) {
            if (*(statusWork + 0x28) < 0xA) {
                *(statusWork + 0x29) = 0;
            }
            *(statusWork + 0x28) -= 2;
        } else {
            if (*(statusWork + 0x28) >= 0x51) {
                *(statusWork + 0x29) = 1;
            }
            *(statusWork + 0x28) += 2;
        }
        systemWork = &gSysFlag;
        if ((*systemWork < 0) && (*(statusWork + 0x1A) >= 2)) {
            if (*(u16 *)(gameWork + 0x211C) & 0x1000) {
                mapNo = *(g_mapUpFloorTable + *(statusWork + 0x1A));
                if ((mapNo >= 2) && (checkBitFlag((s32)((u8 *)systemWork + 0x4D94), (u32)mapNo) != 0)) {
                    *(statusWork + 0x1A) = *(g_mapUpFloorTable + *(statusWork + 0x1A));
                }
            }
            if (*(u16 *)(gameWork + 0x211C) & 0x4000) {
                mapNo = *(g_mapDownFloorTable + *(statusWork + 0x1A));
                if ((mapNo >= 2) && (checkBitFlag((s32)&D_800D48C0, (u32)mapNo) != 0)) {
                    *(statusWork + 0x1A) = *(g_mapDownFloorTable + *(statusWork + 0x1A));
                }
            }
            if (prevMapNo != *(statusWork + 0x1A)) {
                *(statusWork + 2) = 4;
                soundEffect(0x04040000, 0);
            }
        }
        if (*(s32 *)(gameWork + 0x2128) & 0x2000) {
            *(statusWork + 2) = 2;
            soundEffect(0x04050000, 0);
        }
        if (*(statusWork + 2) == 3) {
            drawMapScreen();
        }
        break;
    case 4:
        entryOffsetReload = *(u16 *)(D_800AA9FA + (*(statusWork + 0x1A) << 3));
        entryOffsetReload <<= 3;
        fileBaseReload = (D_80098DBA << 0x10) + D_80098DB8;
        gCdReadFileNo = 0xAB;
        gCdReadPos = fileBaseReload;
        gCdReadSize = *(s32 *)(D_800A93D0 + entryOffsetReload);
        gCdReadCheck = *(D_800A93D7 + entryOffsetReload);
        gCdReadPos = fileBaseReload + ((*(D_800A93D6 + entryOffsetReload) << 0x10) + *(u16 *)(D_800A93D4 + entryOffsetReload));
        cdReadSectors(0xAB, (u32 *)0x801A0000, 2, D_80011C88);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        setupGpuPrimitive(&sp, 0x801A0000);
        prepareSpritePrimitive(0);
        initMapScreenPrims();
        *(statusWork + 0x28) = 2;
        *(statusWork + 0x29) = 0;
        *(statusWork + 0x2) = 3;
        break;
    }
    drawMapScreenGrid();
}
