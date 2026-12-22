/* identical to func_8007E914 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSeqTrackWork[];

/**
 * Activates a sequence channel slot by marking it active and clearing its bit-3 status flag.
 */
void activateSeqChannel(s32 trackIndex, s16 channelIndex) {
    s32 *trackWorkEntry;
    s32 channelOffset;
    void *channel;
    s32 *trackWorkBase;
    s32 trackIndexShifted;

    trackIndexShifted = trackIndex << 0x10;
    trackWorkBase = gSeqTrackWork;
    trackWorkEntry = (s32 *)((trackIndexShifted >> 0xE) + (s32)trackWorkBase);
    channelOffset = channelIndex * 0xB0;
    *(u8 *)(*trackWorkEntry + channelOffset + 0x14) = 1;
    channel = (void *)(channelOffset + *trackWorkEntry);
    *(s32 *)((u8 *)channel + 0x98) &= ~8;
}
