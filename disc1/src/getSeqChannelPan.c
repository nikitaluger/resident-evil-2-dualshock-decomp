extern s16 gSvSeqSepNo;
extern u32 gSeqChannelTable[];

/**
 * Returns the master pan of one sequencer channel and records the selection.
 * seqChannel packs the sequence number in the low byte and the channel in the
 * next byte; gSeqChannelTable[sequence] points at that sequence's channel slots,
 * 0xB0 bytes each, with the pan at +0x5A.
 */
s16 getSeqChannelPan(s16 seqChannel) {
    u8 *channel;

    channel = (u8 *)gSeqChannelTable[seqChannel & 0xFF];
    gSvSeqSepNo = seqChannel;
    channel += ((seqChannel & 0xFF00) >> 8) * 0xB0;
    return *(s16 *)(channel + 0x5A);
}
