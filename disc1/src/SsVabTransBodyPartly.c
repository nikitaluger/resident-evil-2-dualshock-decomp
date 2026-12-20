void SpuSetTransferMode(s32);
void spuSetInTransfer(s32);
s32 spuSetTransferAddr(s32);
u32 spuWriteVabDataPartly(s32, u32);
extern u32 spuTransferRemain;
extern s16 spuTransferVabId;
extern u8 gSvVabUsed[];
extern s32 gSvVabTotalSize[];
extern s32 gSvVabStartAddr[];

/**
 * Transfers part of a VAB body into SPU RAM. On the first chunk it looks up the VAB's size and start
 * address and sets the SPU transfer address; later calls continue the same transfer. Returns the VAB
 * id when finished, -2 while bytes remain, or -1 if the VAB is not loaded or another transfer is
 * active.
 */
s32 SsVabTransBodyPartly(s32 addr, u32 size, s32 vabId) {
    s32 vabId16;
    s32 curVabId;
    u32 remainSize;
    u32 chunkSize;
    s32 result;
    s32 vabIdCopy;

    vabIdCopy = vabId;
    if ((u16)vabId >= 0x11U) {
        spuSetInTransfer(0);
        return -1;
    }
    vabId16 = (s16)vabId;
    if (gSvVabUsed[vabId16] != 2) {
        spuSetInTransfer(0);
        return -1;
    }
    if (spuTransferRemain == 0) {
        spuTransferVabId = (s16)vabIdCopy;
        spuTransferRemain = gSvVabTotalSize[vabId16];
        SpuSetTransferMode(0);
        spuSetTransferAddr(gSvVabStartAddr[vabId16]);
    }
    curVabId = spuTransferVabId;
    if (curVabId != vabId16) {
        spuSetInTransfer(0);
        return -1;
    }
    chunkSize = size;
    if (spuTransferRemain < chunkSize) {
        chunkSize = spuTransferRemain;
    }
    spuSetInTransfer(1);
    spuWriteVabDataPartly(addr, chunkSize);
    remainSize = spuTransferRemain - chunkSize;
    spuTransferRemain = remainSize;
    result = -2;
    if (remainSize) {
        return result;
    }
    result = curVabId;
    spuTransferVabId = -1;
    spuTransferRemain = 0;
    gSvVabUsed[result] = 1;

    return result;
}
