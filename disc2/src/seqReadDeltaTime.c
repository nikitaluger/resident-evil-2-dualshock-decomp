/* identical to func_8007C638 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *gSeqTrackWork[];

/**
 * Reads a MIDI-style variable-length delta time from a sequence channel event stream, advances the
 * stream cursor, and accumulates the decoded tick count (scaled by 10) into the channel's pending
 * delta. Returns the decoded delta in internal ticks, or 0 when no delay is encoded.
 */
s32 seqReadDeltaTime(s32 trackNo, s16 channel) {
    s32 deltaTicks;
    s32 scaledDelta;
    u8 *cursor;
    u8 *nextCursor;
    u8 nextByte;
    s32 deltaByte;
    void *channelWork;
    s32 trackIndexShift;
    s32 *trackWorkBase;

    trackIndexShift = trackNo << 0x10;
    trackWorkBase = gSeqTrackWork;
    channelWork = (void *)((u32)*(s32 *)((trackIndexShift >> 0xE) + (s32)trackWorkBase) + channel * 0xB0);
    cursor = *(u8 **)channelWork;
    *(u8 **)channelWork = cursor + 1;
    deltaByte = *cursor;
    if (deltaByte == 0)
    {
        return 0;
    }
    if (deltaByte & 0x80)
    {
        deltaByte &= 0x7F;
        do
        {
            nextCursor = *(u8 **)channelWork;
            *(u8 **)channelWork = nextCursor + 1;
            nextByte = *nextCursor;
            deltaByte = (deltaByte << 7) + (nextByte & 0x7F);
        } while (nextByte & 0x80);
        scaledDelta = deltaByte * 4;
    }
    else
    {
      scaledDelta = deltaByte * 4;
    }
    deltaTicks = (scaledDelta + deltaByte) * 2;
    *(s32 *)((u8 *)channelWork + 0x88) += deltaTicks;
    return deltaTicks;
}
