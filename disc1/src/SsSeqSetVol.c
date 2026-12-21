extern SeqChannel *gSeqChannelTable[];
void SsVmSetSeqVol(s32 seqIndex, u16 volume, u16 pan, s32 fromVm);

/**
 * Sets a sequence's master volume and pan on its channel record, or hands them
 * to the sequence VM when the channel is under VM control (flags == 1).
 */
void SsSeqSetVol(s16 seqIndex, s16 volume, s16 pan) {
    SeqChannel *channel;

    channel = gSeqChannelTable[seqIndex];
    if (channel->flags != 1) {
        channel->seqVol = volume;
        channel->seqPan = pan;
    } else {
        SsVmSetSeqVol(seqIndex, volume, pan, 1);
    }
}
