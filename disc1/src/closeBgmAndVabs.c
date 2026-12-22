void sndSeqClose(s16);
void SsSeqStop(s16);
s32 SsIsEos(s8, s32);
s32 svmResetAllVoices(s32);
void SsVabClose(s8);
extern s8 Reverb_flg;
extern u8 Vab_id[];
extern u8 gBgmChannel[];
extern s8 gBgmSeqId;
extern s32 D_800D75DA;
extern s32 gBgmVabSize;
extern s32 RoomVbSize;

/**
 * Stops and closes the BGM sequences of all three BGM slots and closes every loaded VAB, then clears
 * the reverb flag and the room VAB state. Called when the sound system is torn down or reinitialized
 * (room changes, title/menu startup).
 */
void closeBgmAndVabs(void) {
    s32 slotOffset;
    s8 *pSeqId;
    s8 *pVabId;
    s8 seqId;
    s8 vabId;
    s32 noVabId;

    pSeqId = &gBgmSeqId;
    slotOffset = 0;
    RoomVbSize = 0;
    gBgmVabSize = 0;
    Reverb_flg = 0;
    do {
        if (gBgmChannel[slotOffset] != 0) {
            if ((SsIsEos(*pSeqId, 0) << 0x10) != 0) {
                SsSeqStop((s16) *pSeqId);
            }
            gBgmChannel[slotOffset] = 0;
        }
        seqId = *pSeqId;
        if (seqId >= 0) {
            sndSeqClose((s16) seqId);
            (&gBgmSeqId)[slotOffset] = -1;
        }
        pSeqId += 8;
        slotOffset += 8;
    } while ((u32) pSeqId < (u32) &D_800D75DA);
    svmResetAllVoices(0);
    noVabId = -1;
    pVabId = Vab_id;
    do {
        vabId = *pVabId;
        if (vabId != noVabId) {
            SsVabClose(vabId);
            *pVabId = noVabId;
        }
        pVabId += 1;
    } while ((u32) pVabId < (u32) (Vab_id + 7));
}
