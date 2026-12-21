/* identical to func_801C3228 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
void memCopyBytes(u8 *, u8 *, s32);
extern u8 gGpuWork[];
extern s32 D_800CE594;
extern u32 gSysFlag[];
extern s32 gStatusFlag;
extern u8 D_800CFBB8;
extern s32 doorSoundPos;
extern s32 gPlayerPosY;
extern s32 D_800CFBF0;
extern u16 gPlayerCdirY;
extern s32 D_800D465C;
extern u8 D_800D4666;
extern s16 D_800D467E;
extern s16 D_800D4682;
extern u8 g_fileSlot[];
extern u8 gEquipItemNo;
extern u8 g_fileEquipItemId;
extern u8 D_800DFD0E;
extern u8 D_800E8720;
extern u8 gBgmVolume;

/**
 * Packs the live game state into the save-data header before a memory card write: mirrors the volumes,
 * equipped item, player life/poison, status flags and play time (accumulated only while the game is
 * not paused) so the file screen can serialize them.
 */
void pushSaveData(void) {
    u8 *pGame;
    s32 playTime;

    pGame = gGpuWork;
    D_800D4666 = D_800CFBB8;
    D_800D467E = (s16)doorSoundPos;
    *(s16 *)((u8 *)&D_800D467E + 2) = (s16)gPlayerPosY;
    D_800D4682 = (s16)D_800CFBF0;
    *(u16 *)(g_fileSlot + 0x18) = (u16)gPlayerCdirY;
    if (gSysFlag[0] & 0x200000) {
        D_800D465C = 0;
    } else {
        playTime = D_800D465C + (vblankTimer(-1) - D_800CE594);
        D_800D465C = playTime;
        D_800CE594 = vblankTimer(-1);
    }
    pGame[0x84D4] = g_fileEquipItemId;
    pGame[0x84D5] = gEquipItemNo;
    if (gSysFlag[0] & 0x01000000) {
        gStatusFlag |= 0x4000;
        *(u16 *)(pGame + 0x84CE) = *(u16 *)(pGame + 0x8642);
        memCopyBytes(pGame + 0x8A10, pGame + 0x39B4, 0x3C);
    }
    if (gSysFlag[0] & 0x20) {
        gStatusFlag |= 0x04000000;
    }
    if (gSysFlag[0] & 0x80000) {
        gStatusFlag |= 0x20000000;
    }
    if (gSysFlag[0] & 0x40) {
        gStatusFlag |= 2;
    }
    *(s32 *)(pGame + 0x84D0) = *(s32 *)(pGame + 0x39F0);
    *(u16 *)(pGame + 0x84D6) = *(u16 *)(pGame + 0x3B66);
    pGame[0x84CB] = pGame[0x3C2A];
    *(u16 *)(pGame + 0x84CC) = *(u16 *)(pGame + 0x3C28);
    pGame[0x84C8] = D_800E8720;
    pGame[0x84C9] = gBgmVolume;
    pGame[0x84C5] = pGame[0x23F9];
    pGame[0x84CA] = D_800DFD0E;
}
