extern u8 D_800108C8;
extern u16 cdFile1D5PosLo;
extern u8 cdFile1D5PosHi;
extern u8 D_8009970B;
extern u16 cdFile1D6PosLo;
extern u8 cdFile1D6PosHi;
extern u8 D_80099713;
extern s32 cdFile1D5ChunkOffset;
extern s32 cdFile1D5ChunkSize;
extern u8 g_cdFile1D5PartSum;
extern s32 cdFile1D6ChunkOffset;
extern s32 cdFile1D6ChunkSize;
extern u8 gCdEmd0Sum;
extern u8 gSelectedOption;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern s16 gCdReadFileNo;
extern u8 gCdReadCheck;
u32 cdReadSectors(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);

/**
 * Loads one piece of an enemy model from CD into pDst.  partId is the enemy
 * type shifted left twice, plus 2 for the texture (TIM) piece or 3 for the
 * model (TMD) piece; it indexes the per-piece chunk offset/size tables, and the
 * current game state (gSelectedOption) decides whether CD file 0x1D5 or 0x1D6 is
 * read.  Fills the CD ring record (file number, start CD position, byte size)
 * and returns what cdReadSectors reports, the number of bytes loaded;
 * initEnemyModel calls it once per piece and uses the result to find the end of
 * the loaded data.
 */
u32 loadEnemyModelData(s32 partId, u32 *pDst) {
    s32 partEntryOfs1d6;
    s32 partEntryOfs1d5;
    s32 chunkOffset1d5;
    s32 cdPos1d5;
    u8 partParam1d5;
    s32 cdFile1d5;
    s32 chunkOffset1d6;
    s32 cdPos1d6;
    u8 partParam1d6;
    s32 cdFile1d6;
    s32 gameState;

    if (gSelectedOption == 0xD) {
        goto block_7;
    }
    gameState = gSelectedOption;
    if (gameState < 0xE) {
        if (gSelectedOption == 0xB) {
            goto block_7;
        }
    } else {
        if (gSelectedOption == 0xE) {
            goto block_8;
        }
    }
    if (gSelectedOption & 1) {
        goto block_8;
    }
block_7:
    partEntryOfs1d5 = partId * 8;
    gCdReadFileNo = 0x1D5;
    cdFile1d5 = 0x1D5;
    gCdReadSize = *((s32 *)((s8 *)&cdFile1D5ChunkSize + partEntryOfs1d5));
    chunkOffset1d5 = *((s32 *)((s8 *)&cdFile1D5ChunkOffset + partEntryOfs1d5));
    gCdReadPos = chunkOffset1d5;
    D_8009970B = *((u8 *)((s8 *)&g_cdFile1D5PartSum + partId));
    cdPos1d5 = (cdFile1D5PosHi << 0x10) + cdFile1D5PosLo;
    partParam1d5 = *((u8 *)((s8 *)&g_cdFile1D5PartSum + partId));
    gCdReadPos = chunkOffset1d5 + cdPos1d5;
    gCdReadCheck = partParam1d5;
    return cdReadSectors(cdFile1d5, pDst, 3, &D_800108C8);
block_8:
    partEntryOfs1d6 = partId * 8;
    gCdReadFileNo = 0x1D6;
    cdFile1d6 = 0x1D6;
    gCdReadSize = *((s32 *)((s8 *)&cdFile1D6ChunkSize + partEntryOfs1d6));
    chunkOffset1d6 = *((s32 *)((s8 *)&cdFile1D6ChunkOffset + partEntryOfs1d6));
    gCdReadPos = chunkOffset1d6;
    D_80099713 = *((u8 *)((s8 *)&gCdEmd0Sum + partId));
    cdPos1d6 = (cdFile1D6PosHi << 0x10) + cdFile1D6PosLo;
    partParam1d6 = *((u8 *)((s8 *)&gCdEmd0Sum + partId));
    gCdReadPos = chunkOffset1d6 + cdPos1d6;
    gCdReadCheck = partParam1d6;
    return cdReadSectors(cdFile1d6, pDst, 3, &D_800108C8);
}
