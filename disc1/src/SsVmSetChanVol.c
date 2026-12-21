void SsVmSetVolRamp(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
s16 SsVmGetSeqVol(s16 arg0, u16 *arg1, u16 *arg2);
extern char gSeqChannelTable[];

/**
 * Sets a sequencer channel's volume, clamped to the sequence's current volume limits, and ramps it
 * over the given duration. Afterwards it marks the channel's volume as changed (sets flag 0x20) and
 * clears flag 0x10 in the channel flags.
 */
void SsVmSetChanVol(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 seqVol;
    u16 seqPan;
    s16 vol;

    vol = arg2;
    SsVmGetSeqVol((s16)(arg0 | (arg1 << 8)), &seqVol, &seqPan);
    if (seqVol < arg2) {
        vol = seqVol;
    } else if (seqPan < arg2) {
        vol = seqPan;
    }
    SsVmSetVolRamp(arg0, arg1, vol, arg3);
    *(s32 *)(*(u8 **)((char *)gSeqChannelTable + arg0 * 4) + arg1 * 0xB0 + 0x98) |= 0x20;
    *(s32 *)(*(u8 **)((char *)gSeqChannelTable + arg0 * 4) + arg1 * 0xB0 + 0x98) &= ~0x10;
}
