extern u8 gSvVabUsed[];
extern s32 gSvVabStartAddr[];
extern s32 gSvVabTotalSize[];
void SpuSetTransferMode(s32 arg0);
s32 spuSetTransferAddr(s32 arg0);
s32 spuWriteBlock(s32 arg0, u32 arg1);
void spuSetInTransfer(s32 arg0);

/**
 * Transfers a VAB body from main RAM to SPU RAM for an opened VAB slot. Returns the VAB id on success,
 * or -1 if the id is invalid or the slot is not ready.
 */
s16 SsVabTransBody(s32 eeAddr, s16 vabId) {
    s32 offset;
    s32 startAddr;

    if ((vabId >= 0) && (vabId < 0x11)) {
        if (gSvVabUsed[vabId] == 2) {
            offset = vabId * 4;
            startAddr = *(s32 *)((u8 *)gSvVabStartAddr + offset);
            SpuSetTransferMode(0);
            spuSetTransferAddr(startAddr);
            spuWriteBlock(eeAddr, *(s32 *)((u8 *)gSvVabTotalSize + offset));
            gSvVabUsed[vabId] = 1;
            return vabId;
        }
    }
    spuSetInTransfer(0);
    return -1;
}
