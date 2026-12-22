/* identical to func_800845E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern s16 g_svmSeqSepNo;
extern u32 gSeqTrackWork[];

/**
 * Reads the current left/right volume of a sequence track into the two out parameters and returns the
 * track id. The track id is packed: its low byte selects a work block from gSeqTrackWork and its high
 * byte selects one 0xB0-byte track inside that block; the id is also kept in g_svmSeqSepNo.
 */
s16 ssGetSeqVol(s16 trackId, u16 *pVolLeft, u16 *pVolRight) {
    u8 *pTrack;
    s16 *pSepNo;

    pTrack = (u8 *)gSeqTrackWork[(u8)trackId];
    do { pSepNo = &g_svmSeqSepNo; } while (0);
    *pSepNo = trackId;
    pTrack += ((trackId & 0xFF00) >> 8) * 0xB0;
    *pVolLeft = *(u16 *)(pTrack + 0x58);
    *pVolRight = *(u16 *)(pTrack + 0x5A);
    return *pSepNo;
}
