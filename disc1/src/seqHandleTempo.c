extern s32 *gSeqChannelTable[];
extern s32 gSeqTempo;
s32 readSeqDeltaTime(s32 arg0, s16 arg1);

/**
 * Handles the sequencer's tempo command for a channel track.
 *
 * Reads a 24-bit tempo value from the track's byte stream, converts it to a
 * tick rate (0x03938700 / tempo), stores it, and derives the two timing
 * divisors at +0x52/+0x54, clamped against the current tempo setting. It then
 * caches the value returned by readSeqDeltaTime at +0x90.
 */
void seqHandleTempo(s16 chanId, s16 track) {
    s32 tickRate;
    u32 maxRate;
    u32 scaledRate;
    u32 subDiv;
    u32 rate;
    u8 *stream;
    void *chan;
    s32 chanOfs;
    s32 *chanTable;
    u8 tempoHi;
    u8 tempoMid;
    u8 tempoLo;

    chanOfs = chanId << 0x10;
    chanTable = gSeqChannelTable;
    chan = (void *)((u32)*(s32 *)((chanOfs >> 0xE) + (s32)chanTable) + track * 0xB0);
    stream = *(u8 **)chan;
    *(u8 **)chan = stream + 1;
    tempoHi = *stream;
    *(u8 **)chan = stream + 2;
    tempoMid = stream[1];
    *(u8 **)chan = stream + 3;
    tempoLo = stream[2];
    tickRate = 0x03938700 / (s32)((tempoHi << 0x10) | (tempoMid << 0x8) | tempoLo);
    scaledRate = *(s16 *)((u8 *)chan + 0x50) * tickRate;
    rate = scaledRate * 0xA;
    maxRate = ((gSeqTempo << 4) - gSeqTempo) << 2;
    *(s32 *)((u8 *)chan + 0x94) = tickRate;
    if ((u32)rate < maxRate) {
        rate = (u32)(gSeqTempo * 0x258) / scaledRate;
        *(s16 *)((u8 *)chan + 0x52) = (s16)rate;
        *(s16 *)((u8 *)chan + 0x54) = (s16)rate;
    } else {
        *(s16 *)((u8 *)chan + 0x52) = -1;
        subDiv = (u32)(*(s16 *)((u8 *)chan + 0x50) * *(s32 *)((u8 *)chan + 0x94) * 0xA) / maxRate;
        *(s16 *)((u8 *)chan + 0x54) = (s16)subDiv;
        if ((u32)(gSeqTempo * 0x1E) < (u32)((*(s16 *)((u8 *)chan + 0x50) * *(s32 *)((u8 *)chan + 0x94) * 0xA) % maxRate)) {
            *(s16 *)((u8 *)chan + 0x54) = (s16)(subDiv + 1);
        }
    }
    *(s32 *)((u8 *)chan + 0x90) = readSeqDeltaTime((s32)chanId, track);
}
