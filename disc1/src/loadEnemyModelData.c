extern u8 D_800108C8;
extern u16 D_80099750;
extern u8 D_80099752;
extern u8 D_80099753;
extern u16 D_80099758;
extern u8 D_8009975A;
extern u8 D_8009975B;
extern s32 D_8009ADF4;
extern s32 D_8009ADF8;
extern u8 D_8009B754;
extern s32 D_8009B880;
extern s32 D_8009B884;
extern u8 D_8009C1E0;
extern u8 D_800CFC00;
extern s32 D_800D5308;
extern s32 D_800D5314;
extern s16 D_800D531C;
extern u8 D_800D531E;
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

    if (D_800CFC00 == 0xD) {
        goto block_7;
    }
    sceneState = D_800CFC00;
    if (sceneState < 0xE) {
        if (D_800CFC00 == 0xB) {
            goto block_7;
        }
    } else {
        if (D_800CFC00 == 0xE) {
            goto block_8;
        }
    }
    if (D_800CFC00 & 1) {
        goto block_8;
    }
block_7:
    entryOfs = arg0 * 8;
    D_800D531C = 0x1D5;
    cdFileNo = 0x1D5;
    D_800D5308 = *((s32 *)((s8 *)&D_8009ADF8 + entryOfs));
    dataAddr = *((s32 *)((s8 *)&D_8009ADF4 + entryOfs));
    D_800D5314 = dataAddr;
    D_80099753 = *((u8 *)((s8 *)&D_8009B754 + arg0));
    baseOfs = (D_80099752 << 0x10) + D_80099750;
    sectorCount = *((u8 *)((s8 *)&D_8009B754 + arg0));
    D_800D5314 = dataAddr + baseOfs;
    D_800D531E = sectorCount;
    return CdRead(cdFileNo, arg1, 3, &D_800108C8);
block_8:
    entryOfs2 = arg0 * 8;
    D_800D531C = 0x1D6;
    cdFileNo2 = 0x1D6;
    D_800D5308 = *((s32 *)((s8 *)&D_8009B884 + entryOfs2));
    dataAddr2 = *((s32 *)((s8 *)&D_8009B880 + entryOfs2));
    D_800D5314 = dataAddr2;
    D_8009975B = *((u8 *)((s8 *)&D_8009C1E0 + arg0));
    baseOfs2 = (D_8009975A << 0x10) + D_80099758;
    sectorCount2 = *((u8 *)((s8 *)&D_8009C1E0 + arg0));
    D_800D5314 = dataAddr2 + baseOfs2;
    D_800D531E = sectorCount2;
    return CdRead(cdFileNo2, arg1, 3, &D_800108C8);
}
