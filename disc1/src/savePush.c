void mem_cpy(u8 *, u8 *, s32);
extern u8 gGame[];
extern s32 gLastVsync;
extern u32 gSystemFlg[];
extern s32 gGameStatusFlags;
extern u8 gGameMode;
extern s32 Player_Pos_x;
extern s32 Player_Pos_y;
extern s32 Player_Pos_z;
extern u16 gPlayerFacingY;
extern s32 gGamePlayTime;
extern u8 gSavePlayerId;
extern s16 D_800D46C6;
extern s16 D_800D46CA;
extern u8 File_tag_bk[];
extern u8 gEquipNo;
extern u8 gEquipItemId;
extern u8 gKeyConfigPending;
extern u8 Volume_Se;
extern u8 gVolumeBgm;

/**
 * Save_push(): snapshots the live game state into the embedded save buffer G.SaveData
 * (gGame+0x82BC) before a memory-card write. It fills in player id, equipment, life/poison,
 * volume/key settings and the EX-battle records, maps system flags onto status flags, and
 * accumulates play time from the VSync counter.
 */
void savePush(void) {
    u8 *pGame;
    s32 playTime;

    pGame = gGame;
    gSavePlayerId = gGameMode;                       /* SaveData.Pl_id        = live player id */
    D_800D46C6 = (s16)Player_Pos_x;                  /* SaveData+0x222/0x224/0x226 (three s16) */
    *(s16 *)((u8 *)&D_800D46C6 + 2) = (s16)Player_Pos_y;
    D_800D46CA = (s16)Player_Pos_z;
    *(u16 *)(File_tag_bk + 0x18) = (u16)gPlayerFacingY;
    if (gSystemFlg[0] & 0x200000) {
        gGamePlayTime = 0;
    } else {
        playTime = gGamePlayTime + (vsyncService(-1) - gLastVsync);
        gGamePlayTime = playTime;
        gLastVsync = vsyncService(-1);
    }
    pGame[0x84D4] = gEquipItemId;                    /* SaveData.Equip_id     */
    pGame[0x84D5] = gEquipNo;                    /* SaveData.Equip_no     */
    if (gSystemFlg[0] & 0x01000000) {
        gGameStatusFlags |= 0x4000;                    /* EX battle: mark the save as EX */
        *(u16 *)(pGame + 0x84CE) = *(u16 *)(pGame + 0x8642);  /* Dummy16     = Sce_timer  */
        mem_cpy(pGame + 0x8A10, pGame + 0x39B4, 0x3C);        /* Ex_rec[3] + Ex_run_time */
    }
    if (gSystemFlg[0] & 0x20) {
        gGameStatusFlags |= 0x04000000;
    }
    if (gSystemFlg[0] & 0x80000) {
        gGameStatusFlags |= 0x20000000;
    }
    if (gSystemFlg[0] & 0x40) {
        gGameStatusFlags |= 2;
    }
    *(s32 *)(pGame + 0x84D0) = *(s32 *)(pGame + 0x39F0);      /* Status_bak    = Status_flg    */
    *(u16 *)(pGame + 0x84D6) = *(u16 *)(pGame + 0x3B66);      /* Pl_life                      */
    pGame[0x84CB] = pGame[0x3C2A];                            /* Pl_poison_down               */
    *(u16 *)(pGame + 0x84CC) = *(u16 *)(pGame + 0x3C28);      /* Pl_poison_timer              */
    pGame[0x84C8] = Volume_Se;                    /* SaveData.Vol_Se       */
    pGame[0x84C9] = gVolumeBgm;                    /* SaveData.Vol_Bgm      */
    pGame[0x84C5] = pGame[0x23F9];                 /* SaveData.Stereo       */
    pGame[0x84CA] = gKeyConfigPending;                    /* SaveData.Key_idx      */
}
