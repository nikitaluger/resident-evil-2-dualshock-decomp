/* identical to loadDoorSound in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 Sound_size;
    u16 Data_size;
    u32 Sector_offset;
    u8 Sound_sum;
    u8 Data_sum;
    u16 Free;
} DOOR_INFO;

typedef struct {
    u8 b[0xC38];
} SND_RAW;

typedef struct {
    u8 Edt[0xC30];
    u32 Vh_offset;
    u32 Pad;
} DOOR_SND_HEAD;

void cdWatchdog(void);
s16 ssVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2);
s16 ssVabTransCompleted(s16 arg0);
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void bgSetMode(u32 arg0, u32 arg1);
void spuSetTransferMode(s32 arg0);
void releaseVabSlot(s16 arg0);
s16 ssVabTransBody(s32 arg0, s16 arg1);
s32 taskSleep();

extern s32 *gDoorWorkPtr[];
extern u16 gDoorSoundFileNo[];
extern u8 gDoorSoundInfo[];
extern u16 gDoorSectorLo[];
extern u8 gDoorSectorHi[];
extern u8 D_8001084C[];
extern s32 g_doorBusy;
extern s32 gSysFlag;
extern s32 gGameStatusFlag[];
extern s8 gVabId[];
extern u8 gCd[];
extern s32 gVabHeadTable;
extern s32 gEdtTable;
extern s32 gCdWatchdogCount;

/**
 * Loads the VAB sound bank for the door the player is passing through: reads the door's sound file
 * from CD into the sound buffer, opens the VAB header, transfers its body and retries on timeouts.
 * Waits for the transfer to finish, then clears the door-load status flag.
 */
void loadDoorSound(void) {
    s16 bgCleared;
    u32 Sound_size;
    u8 *doorInfo;
    u8 doorNo;
    u32 fileNo;
    u32 waitCount;
    u8 Sound_sum;
    s16 vabResult;
    u32 loadAddress;
    u8 *cdRegs;
    s8 *vabSlot;

    bgCleared = 0;
    cdRegs = gCd;
    doorNo = ((u8 *)gDoorWorkPtr[0])[0xC];
retry:
    spuSetTransferMode(0);
    doorInfo = gDoorSoundInfo + ((u8 *)gDoorWorkPtr[0])[0xC] * 12;
    gGameStatusFlag[0] |= 0x20000;
    while (g_doorBusy != 0) {
        taskSleep(1);
    }
    fileNo = gDoorSoundFileNo[doorNo];
    Sound_size = *(u16 *)doorInfo;
    Sound_sum = doorInfo[8];
    *(u32 *)(cdRegs + 0x14) = gDoorSectorLo[fileNo * 4] + ((u32)gDoorSectorHi[fileNo * 8] << 16);
    loadAddress = 0x801A1000 - Sound_size;
    *(u32 *)(cdRegs + 8) = Sound_size;
    *(u8 *)(cdRegs + 0x1E) = Sound_sum;
    cdReadSectors(fileNo, (u32 *)loadAddress, 3, D_8001084C);
    *(SND_RAW *)0x801FB700 = *(SND_RAW *)loadAddress;
    gEdtTable = 0x801FB700;
    gVabHeadTable = ((DOOR_SND_HEAD *)0x801FB700)->Vh_offset + 0x801FB700;
    vabSlot = gVabId;
    if (*vabSlot >= 0) {
        releaseVabSlot(*vabSlot);
        *vabSlot = -1;
    }
    waitCount = 0;
    while ((vabResult = ssVabTransCompleted(0)) == 0) {
        taskSleep(1);
    }
    do {
        vabResult = ssVabOpenHeadSticky(gVabHeadTable, 0, 0x3DC50);
        gVabId[0] = (s8)vabResult;
        if ((gSysFlag & 0x10000) == 0 && !bgCleared) {
            bgSetMode(2, 0);
            bgCleared = 1;
        }
        taskSleep(1);
        waitCount++;
        if (waitCount > 0xB4) {
            goto retry;
        }
    } while ((s8)gVabId[0] == -1);
    waitCount = 0;
    do {
        taskSleep(1);
        waitCount++;
        if (waitCount > 0xB4) {
            goto retry;
        }
        vabResult = ssVabTransBody(0x801A1C38 - Sound_size, (s16)gVabId[0]);
    } while (vabResult == -1);
    gCdWatchdogCount = 0;
    do {
        cdWatchdog();
        if ((gSysFlag & 0x10000) == 0 && !bgCleared) {
            bgSetMode(2, 0);
            bgCleared = 1;
        }
        taskSleep(1);
        vabResult = ssVabTransCompleted(0);
    } while (vabResult == 0);
    gGameStatusFlag[0] &= ~0x20000;
}
