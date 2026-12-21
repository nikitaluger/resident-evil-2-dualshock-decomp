extern char gSeqChannelTable[];

/**
 * Restarts a sequencer channel: resets repeat counters, clears active voice/control flags, sets play
 * mode to running, rewinds readPtr to the sequence start, and marks the channel active.
 */
void restartSeqChannel(s32 seqIndex, s16 channelIndex) {
    char *seqEntry;
    char *channelsBase;
    s32 seqIndexShifted;
    s32 channelOffset;
    u8 *channelBytes2;
    u8 *channel;
    u8 *channelBytes;
    u8 *channelBytes3;
    u8 *channelBytes4;
    u8 *channelBytes5;
    u8 *channelBytes6;

    seqIndexShifted = seqIndex << 0x10;
    channelsBase = gSeqChannelTable;
    seqEntry = (seqIndexShifted >> 0xE) + channelsBase;
    channelOffset = channelIndex * 0xB0;
    channel = *(s32 *)seqEntry + channelOffset;
    *(s8 *)(channel + 0x20) = 1;
    *(s8 *)(channel + 0x21) = 0;
    channelBytes = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes + 0x98) &= ~0x100;
    channelBytes3 = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes3 + 0x98) &= ~8;
    channelBytes4 = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes4 + 0x98) &= ~2;
    channelBytes5 = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes5 + 0x98) &= ~4;
    channelBytes6 = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes6 + 0x98) &= ~0x200;
    *(s8 *)(channel + 0x14) = 1;
    *(s32 *)(channel + 0) = *(s32 *)(channel + 4);
    channelBytes2 = channelOffset + *(s32 *)seqEntry;
    *(s32 *)(channelBytes2 + 0x98) |= 1;
}
