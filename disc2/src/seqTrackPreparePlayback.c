/* identical to func_8007CA34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gSeqTrackWork[];
void ssGetSeqVol(s16 arg0, s32 arg1, s32 arg2);

/**
 * Loads the current sequence volume into the track channel's working volume slots and updates playback flags (clears bits 0 and 3, sets bit 2).
 */
void seqTrackPreparePlayback(s32 trackNo, s16 channel) {
    char *trackBase;
    char *trackTable;
    s32 trackOff;
    s32 trackWork;
    s32 channelOff;
    char *trackPtr;
    char *trackPtr2;
    char *trackPtr3;

    trackOff = trackNo << 0x10;
    trackTable = gSeqTrackWork;
    trackBase = (trackOff >> 0xE) + trackTable;
    channelOff = channel * 0xB0;
    trackWork = *(s32 *)trackBase + channelOff;
    ssGetSeqVol((s16)(trackNo | (channel << 8)), trackWork + 0x5C, trackWork + 0x5E);
    trackPtr = channelOff + *(s32 *)trackBase;
    *(s32 *)(trackPtr + 0x98) &= ~1;
    trackPtr2 = channelOff + *(s32 *)trackBase;
    *(s32 *)(trackPtr2 + 0x98) &= ~8;
    trackPtr3 = channelOff + *(s32 *)trackBase;
    *(s32 *)(trackPtr3 + 0x98) |= 2;
}
