/* identical to func_8006ECB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 checkBitFlag(s32 arg0, u32 arg1);
void soundEffect(s32 arg0, s32 arg1);
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void setupGpuPrimitive(s16 *arg0, s32 arg1);
void prepareSpritePrimitive(s32 arg0);
void initMapScreenPrims(void);
extern u8 g_statusScreenWork;
extern u8 fileScreenStep;
extern u8 D_800D5BC2;
extern u8 gItemCounter;
extern u8 D_800D5BD1;
extern u8 gGpuWork[];
extern s32 gSysFlag;
extern s32 keyTrigger;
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

/**
 * Handles the map floor-select screen: blinks the floor cursor, changes floors on input, or loads the
 * selected floor map image.
 */
void updateMapFloorSelect(void) {
    u8 *statusWork;
    u8 *gameWork;
    s32 *systemWork;
    u8 prevFloor;
    u8 nextFloor;
    s32 fileBase;
    s32 entryOffset;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    statusWork = &g_statusScreenWork;
    gameWork = gGpuWork;
    switch (fileScreenStep) {
    case 0:
        prevFloor = D_800D5BC2;
        if (D_800D5BD1 != 0) {
            if (gItemCounter < 0xA) {
                D_800D5BD1 = 0;
            }
            gItemCounter -= 2;
        } else {
            if (gItemCounter >= 0x51) {
                D_800D5BD1 = 1;
            }
            gItemCounter += 2;
        }
        systemWork = &gSysFlag;
        if ((*systemWork < 0) && (*(statusWork + 0x1A) >= 2)) {
            if (*(u16 *)(gameWork + 0x211C) & 0x1000) {
                nextFloor = *(g_mapUpFloorTable + *(statusWork + 0x1A));
                if ((nextFloor >= 2) && (checkBitFlag((s32)((u8 *)systemWork + 0x4D94), (u32)nextFloor) != 0)) {
                    *(statusWork + 0x1A) = *(g_mapUpFloorTable + *(statusWork + 0x1A));
                }
            }
            if (*(u16 *)(gameWork + 0x211C) & 0x4000) {
                nextFloor = *(g_mapDownFloorTable + *(statusWork + 0x1A));
                if ((nextFloor >= 2) && (checkBitFlag((s32)&D_800D48C0, (u32)nextFloor) != 0)) {
                    *(statusWork + 0x1A) = *(g_mapDownFloorTable + *(statusWork + 0x1A));
                }
            }
            if (prevFloor != *(statusWork + 0x1A)) {
                *(statusWork + 2) = 1;
                soundEffect(0x04040000, 0);
                return;
            }
        }
        if ((keyTrigger & 0x4000) || (*(s32 *)(gameWork + 0x2128) & 0x6000)) {
            soundEffect(0x04050000, 0);
            *(statusWork + 1) = 0;
        }
        break;
    case 1:
        entryOffset = *(u16 *)(D_800AA9FA + (D_800D5BC2 << 3)) * 8;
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
        initMapScreenPrims();
        D_800D5BD1 = 0;
        gItemCounter = 2;
        fileScreenStep = 0;
        break;
    }
}
