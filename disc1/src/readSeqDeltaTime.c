extern s32 *gSeqChannelTable[];

/**
 * Reads one MIDI-style variable-length delta time from a sequencer channel's event stream, scales it
 * to ticks (value x 10) and accumulates it in the channel's pending-delta counter at +0x88. Returns
 * the scaled delta, or 0 for a zero byte.
 */
s32 readSeqDeltaTime(s32 seqId, s16 channelId) {
    s32 ticks;
    s32 scaled;
    u8 *pEvent;
    u8 *pEvent2;
    u8 eventByte;
    s32 delta;
    void *pChannel;
    s32 seqShift;
    s32 *channelTable;

    seqShift = seqId << 0x10;
    channelTable = gSeqChannelTable;
    pChannel = (void *)((u32)*(s32 *)((seqShift >> 0xE) + (s32)channelTable) + channelId * 0xB0);
    pEvent = *(u8 **)pChannel;
    *(u8 **)pChannel = pEvent + 1;
    delta = *pEvent;
    if (delta == 0)
    {
        return 0;
    }
    if (delta & 0x80)
    {
        delta &= 0x7F;
        do
        {
            pEvent2 = *(u8 **)pChannel;
            *(u8 **)pChannel = pEvent2 + 1;
            eventByte = *pEvent2;
            delta = (delta << 7) + (eventByte & 0x7F);
        } while (eventByte & 0x80);
        scaled = delta * 4;
    }
    else
    {
      scaled = delta * 4;
    }
    ticks = (scaled + delta) * 2;
    *(s32 *)((u8 *)pChannel + 0x88) += ticks;
    return ticks;
}
