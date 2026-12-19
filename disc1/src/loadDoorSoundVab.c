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

void Snd_cd_watchdog(void);
s16 SsVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2);
s16 SsVabTransCompleted(s16 arg0);
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void bgSetMode(u32 arg0, u32 arg1);
void SpuSetTransferMode(s32 arg0);
void SsVabClose(s16 arg0);
s16 SsVabTransBody(s32 arg0, s16 arg1);
s32 TaskSleep();

extern s32 *D_800CE550[];
extern u16 D_8009A4B0[];
extern u8 D_8009A520[];
extern u16 D_800988A8[];
extern u8 D_800988AA[];
extern u8 D_8001084C[];
extern s32 D_800C3A84;
extern s32 gSystemFlg;
extern s32 gStatusFlags[];
extern s8 Vab_id[];
extern u8 D_800D5300[];
extern s32 pVh_tbl;
extern s32 pEdt_adr;
extern s32 Cd_watchdog_cnt;

/**
 * Loads the current door's sound bank from CD into RAM, opens and transfers its VAB to the SPU,
 * and clears the door-load status flag when transfer completes.
 */
void loadDoorSoundVab(void) {
    s16 bgClearDone;
    u32 soundSize;
    u8 *doorInfo;
    u8 doorNo;
    u32 fileNo;
    u32 waitCtr;
    u8 soundSum;
    s16 vabRet;
    u32 loadAddr;
    u8 *cdWork;
    s8 *vabId;

    bgClearDone = 0;
    cdWork = D_800D5300;
    doorNo = ((u8 *)D_800CE550[0])[0xC];
retry:
    SpuSetTransferMode(0);
    doorInfo = D_8009A520 + ((u8 *)D_800CE550[0])[0xC] * 12;
    gStatusFlags[0] |= 0x20000;
    while (D_800C3A84 != 0) {
        TaskSleep(1);
    }
    fileNo = D_8009A4B0[doorNo];
    soundSize = *(u16 *)doorInfo;
    soundSum = doorInfo[8];
    *(u32 *)(cdWork + 0x14) = D_800988A8[fileNo * 4] + ((u32)D_800988AA[fileNo * 8] << 16);
    loadAddr = 0x801A1000 - soundSize;
    *(u32 *)(cdWork + 8) = soundSize;
    *(u8 *)(cdWork + 0x1E) = soundSum;
    CdRead(fileNo, (u32 *)loadAddr, 3, D_8001084C);
    *(SND_RAW *)0x801FB700 = *(SND_RAW *)loadAddr;
    pEdt_adr = 0x801FB700;
    pVh_tbl = ((DOOR_SND_HEAD *)0x801FB700)->Vh_offset + 0x801FB700;
    vabId = Vab_id;
    if (*vabId >= 0) {
        SsVabClose(*vabId);
        *vabId = -1;
    }
    waitCtr = 0;
    while ((vabRet = SsVabTransCompleted(0)) == 0) {
        TaskSleep(1);
    }
    do {
        vabRet = SsVabOpenHeadSticky(pVh_tbl, 0, 0x3DC50);
        Vab_id[0] = (s8)vabRet;
        if ((gSystemFlg & 0x10000) == 0 && !bgClearDone) {
            bgSetMode(2, 0);
            bgClearDone = 1;
        }
        TaskSleep(1);
        waitCtr++;
        if (waitCtr > 0xB4) {
            goto retry;
        }
    } while ((s8)Vab_id[0] == -1);
    waitCtr = 0;
    do {
        TaskSleep(1);
        waitCtr++;
        if (waitCtr > 0xB4) {
            goto retry;
        }
        vabRet = SsVabTransBody(0x801A1C38 - soundSize, (s16)Vab_id[0]);
    } while (vabRet == -1);
    Cd_watchdog_cnt = 0;
    do {
        Snd_cd_watchdog();
        if ((gSystemFlg & 0x10000) == 0 && !bgClearDone) {
            bgSetMode(2, 0);
            bgClearDone = 1;
        }
        TaskSleep(1);
        vabRet = SsVabTransCompleted(0);
    } while (vabRet == 0);
    gStatusFlags[0] &= ~0x20000;
}
