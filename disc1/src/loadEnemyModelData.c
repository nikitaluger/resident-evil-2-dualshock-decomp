extern u8 D_800108C8;
extern u16 gEnemyModelBaseSectorLo;
extern u8 gEnemyModelBank0SecHigh;
extern u8 gEnemyModelSumByte;
extern u16 gEnemyModelBank1SectorLo;
extern u8 gEnemyModelBank1SecHigh;
extern u8 gEnemyModelBank1SumByte;
extern s32 gCdmd0Pos;
extern s32 D_8009ADF8;
extern u8 gCdmd0Sum;
extern s32 gEnemyModelBank1Table;
extern s32 D_8009B884;
extern u8 gEnemyModelBank1SumTable;
extern u8 gGameMode;
extern s32 Cd_Fsize;
extern s32 Cd_Fsector;
extern s16 Cd_file_no;
extern u8 Cd_Fsum;
u32 CdRead(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);

/**
 * Loads one enemy model data chunk from CD into the caller's buffer. Based on the current scene state
 * it picks one of two file banks, looks up that model's destination address, size and sector count in
 * the matching tables, and issues the CdRead for the TIM or TMD sub-file selected by arg0's low bits.
 */
u32 loadEnemyModelData(s32 arg0, u32 *arg1) {
    s32 entryOfs2;
    s32 entryOfs;
    s32 dataAddr;
    s32 baseOfs;
    u8 sectorCount;
    s32 cdFileNo;
    s32 dataAddr2;
    s32 baseOfs2;
    u8 sectorCount2;
    s32 cdFileNo2;
    s32 sceneState;

    if (gGameMode == 0xD) {
        goto block_7;
    }
    sceneState = gGameMode;
    if (sceneState < 0xE) {
        if (gGameMode == 0xB) {
            goto block_7;
        }
    } else {
        if (gGameMode == 0xE) {
            goto block_8;
        }
    }
    if (gGameMode & 1) {
        goto block_8;
    }
block_7:
    entryOfs = arg0 * 8;
    Cd_file_no = 0x1D5;
    cdFileNo = 0x1D5;
    Cd_Fsize = *((s32 *)((s8 *)&D_8009ADF8 + entryOfs));
    dataAddr = *((s32 *)((s8 *)&gCdmd0Pos + entryOfs));
    Cd_Fsector = dataAddr;
    gEnemyModelSumByte = *((u8 *)((s8 *)&gCdmd0Sum + arg0));
    baseOfs = (gEnemyModelBank0SecHigh << 0x10) + gEnemyModelBaseSectorLo;
    sectorCount = *((u8 *)((s8 *)&gCdmd0Sum + arg0));
    Cd_Fsector = dataAddr + baseOfs;
    Cd_Fsum = sectorCount;
    return CdRead(cdFileNo, arg1, 3, &D_800108C8);
block_8:
    entryOfs2 = arg0 * 8;
    Cd_file_no = 0x1D6;
    cdFileNo2 = 0x1D6;
    Cd_Fsize = *((s32 *)((s8 *)&D_8009B884 + entryOfs2));
    dataAddr2 = *((s32 *)((s8 *)&gEnemyModelBank1Table + entryOfs2));
    Cd_Fsector = dataAddr2;
    gEnemyModelBank1SumByte = *((u8 *)((s8 *)&gEnemyModelBank1SumTable + arg0));
    baseOfs2 = (gEnemyModelBank1SecHigh << 0x10) + gEnemyModelBank1SectorLo;
    sectorCount2 = *((u8 *)((s8 *)&gEnemyModelBank1SumTable + arg0));
    Cd_Fsector = dataAddr2 + baseOfs2;
    Cd_Fsum = sectorCount2;
    return CdRead(cdFileNo2, arg1, 3, &D_800108C8);
}
