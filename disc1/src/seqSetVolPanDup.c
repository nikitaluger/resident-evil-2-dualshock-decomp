void SsVmSetSeqVol(s16, s32, s32, s32);
extern s32 gSeqChannelTable;

/**
 * Duplicate of seqSetVolPan: sets the volume and pan of one sequence channel,
 * addressed by sequence number and channel index. The channel record is 0xB0
 * bytes into that sequence's channel array; when the channel is active
 * (status 1) the change is routed through the voice manager, otherwise the
 * values are stored in the record.
 */
void seqSetVolPanDup(s16 seq, s16 channel, u16 vol, u16 pan) {
    SeqChannel *chan;

    chan = (SeqChannel *)(*(&gSeqChannelTable + seq) + (channel * 0xB0));
    if (chan->flags != 1) {
        chan->seqVol = vol;
        chan->seqPan = pan;
        return;
    }
    SsVmSetSeqVol((s16)(seq | (channel << 8)), vol & 0xFFFF, pan & 0xFFFF, 1);
}
