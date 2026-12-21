extern s32 *gSeqChannelTable[];

/**
 * Handles one sequencer channel event: locates the voice state (0xB0 bytes) of the given channel in
 * the sequence's channel table, sets its byte at 0x14 and clears event bit 0x8 in its status word at
 * 0x98.
 */
void clearSeqChannelEvent(s32 seqIndex, s16 voiceIndex) {
    s32 *ppSeqChannels;
    s32 voiceOffset;
    void *pVoice;
    s32 *seqTable;
    s32 seqIndexShift;

    seqIndexShift = seqIndex << 0x10;
    seqTable = gSeqChannelTable;
    ppSeqChannels = (s32 *)((seqIndexShift >> 0xE) + (s32)seqTable);
    voiceOffset = voiceIndex * 0xB0;
    *(u8 *)(*ppSeqChannels + voiceOffset + 0x14) = 1;
    pVoice = (void *)(voiceOffset + *ppSeqChannels);
    *(s32 *)((u8 *)pVoice + 0x98) &= ~8;
}
