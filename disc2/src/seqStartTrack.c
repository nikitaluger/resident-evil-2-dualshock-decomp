/* identical to func_8007E818 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSeqTrackWork[];

/**
 * Starts a track of a loaded sound sequence: looks up the sequence's track table, resets the track's
 * state and flag bits, copies its current position word, and marks the track active. Called by
 * seqRepeatTrack.
 */
void seqStartTrack(s32 seqIndex, s16 trackIndex) {
    char *pSeqEntry;
    char *trackBase;
    s32 seqOffset;
    s32 trackOffset;
    u8 *pTrack2;
    u8 *pTrack;
    u8 *pFlags;
    u8 *pFlags2;
    u8 *pFlags3;
    u8 *pFlags4;
    u8 *pFlags5;

    seqOffset = seqIndex << 0x10;
    trackBase = gSeqTrackWork;
    pSeqEntry = (seqOffset >> 0xE) + trackBase;
    trackOffset = trackIndex * 0xB0;
    pTrack = *(s32 *)pSeqEntry + trackOffset;
    *(s8 *)(pTrack + 0x20) = 1;
    *(s8 *)(pTrack + 0x21) = 0;
    pFlags = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pFlags + 0x98) &= ~0x100;
    pFlags2 = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pFlags2 + 0x98) &= ~8;
    pFlags3 = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pFlags3 + 0x98) &= ~2;
    pFlags4 = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pFlags4 + 0x98) &= ~4;
    pFlags5 = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pFlags5 + 0x98) &= ~0x200;
    *(s8 *)(pTrack + 0x14) = 1;
    *(s32 *)(pTrack + 0) = *(s32 *)(pTrack + 4);
    pTrack2 = trackOffset + *(s32 *)pSeqEntry;
    *(s32 *)(pTrack2 + 0x98) |= 1;
}
