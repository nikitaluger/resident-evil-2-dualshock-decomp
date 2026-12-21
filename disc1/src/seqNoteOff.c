extern char gSeqChannelTable[];
void SsVmGetSeqVol(s16 arg0, s32 arg1, s32 arg2);

/**
 * Releases (note-off) one track of a sequence channel: latches the track's
 * current volume into its active volume, then clears the playing and sustain
 * state bits and sets the release bit. `channel` selects a gSeqChannelTable entry
 * and `track` selects the 0xB0-byte track inside it.
 */
void seqNoteOff(s32 channel, s16 track) {
    char *pChannel;
    char *pChannelTable;
    s32 chanIndex;
    s32 trackOffset;
    s32 pTrack;
    char *pFlags;
    char *pFlags2;
    char *pFlags3;

    chanIndex = channel << 0x10;
    pChannelTable = gSeqChannelTable;
    pChannel = (chanIndex >> 0xE) + pChannelTable;
    trackOffset = track * 0xB0;
    pTrack = *(s32 *)pChannel + trackOffset;
    SsVmGetSeqVol((s16)(channel | (track << 8)), pTrack + 0x5C, pTrack + 0x5E);
    pFlags = trackOffset + *(s32 *)pChannel;
    *(s32 *)(pFlags + 0x98) &= ~1;
    pFlags2 = trackOffset + *(s32 *)pChannel;
    *(s32 *)(pFlags2 + 0x98) &= ~8;
    pFlags3 = trackOffset + *(s32 *)pChannel;
    *(s32 *)(pFlags3 + 0x98) |= 2;
}
