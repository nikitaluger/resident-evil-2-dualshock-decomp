extern char gSeqChannelTable[];

/**
 * Sets a sequencer channel's volume and ramp: stores the same volume and ramp
 * time into both the left and right channel fields, then derives the step size
 * used to ramp between the current and target volume. Does nothing while the
 * channel is keyed on or muted (flags 4 / 0x100) or when the volume is zero.
 */
void SsVmSetVolRamp(s32 seq, s16 channel, s16 volume, s32 rampTime) {
    s32 flags;
    s32 absVol;
    SeqChannel *chan;

    chan = (SeqChannel *)(*(u8 **)((char *)&gSeqChannelTable + ((seq << 0x10) >> 0xE)) + channel * 0xB0);
    flags = chan->flags;
    if (!(flags & 4)) {
        if (!(flags & 0x100)) {
            if (volume != 0) {
        absVol = (volume >= 0) ? volume : -volume;
        chan->volL = volume;
        chan->vTimeL = rampTime;
        chan->volR = volume;
        chan->vTimeR = rampTime;
        if (rampTime >= absVol) {
            chan->volStep = rampTime / absVol;
            return;
        }
        chan->volStep = -(absVol / rampTime);
            }
        }
    }
}
