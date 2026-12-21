extern u8 gSvVabUsed[];
extern u16 gSvVabCount;
extern s32 gSvVabStartAddr[];
void SpuFree(s32 addr);

/**
 * Closes a VAB sound bank: when the id is valid and this is the bank's last
 * user, frees its SPU memory, marks the slot unused and decrements the
 * loaded-VAB count.
 */
void SsVabClose(s16 vabId) {
    if ((vabId >= 0 && vabId < 0x10) && (gSvVabUsed[vabId] == 1)) {
        SpuFree(gSvVabStartAddr[vabId]);
        gSvVabUsed[vabId] = 0;
        gSvVabCount -= 1;
    }
}
