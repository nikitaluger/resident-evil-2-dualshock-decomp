/* identical to ssGetSeqTrackVolRight in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in playVoiceById (matched), with its names changed by decompdecomp */
extern s16 g_svmSeqSepNo;
extern u32 gSeqTrackWork[];

/**
 * Returns the volume field at +0x58 for a packed sequence track ID (low byte selects work block, high
 * byte selects 0xB0-byte track) and records the track ID in g_svmSeqSepNo.
 */
s16 ssGetSeqTrackVol(s16 trackId) {
    u8 *pTrack;

    pTrack = (u8 *)gSeqTrackWork[trackId & 0xFF];
    g_svmSeqSepNo = trackId;
    pTrack += ((trackId & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(pTrack + 0x58);
}
