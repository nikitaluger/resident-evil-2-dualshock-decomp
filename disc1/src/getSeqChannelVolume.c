extern s16 gSvSeqSepNo;
extern u32 gSeqChannelTable[];

/**
 * Returns the master volume of one sequencer channel and records the selection.
 * seqChannel packs the sequence number in the low byte and the channel in the
 * next byte; gSeqChannelTable[sequence] is that sequence's array of SeqChannel
 * slots, 0xB0 bytes each.
 */
s16 getSeqChannelVolume(s16 seqChannel) {
    SeqChannel *channel;

    channel = (SeqChannel *)gSeqChannelTable[seqChannel & 0xFF];
    gSvSeqSepNo = seqChannel;
    channel += (seqChannel & 0xFF00) >> 8;
    return channel->seqVol;
}
