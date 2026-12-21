extern s16 gSvSeqSepNo;
extern u32 gSeqChannelTable[];

/**
 * Looks up a sequence channel from gSeqChannelTable (low byte of seqNo selects the entry, the high
 * byte adds a 0xB0-byte bank offset), copies its 16-bit volume fields at 0x58 and 0x5A to the caller's
 * two output pointers, and returns seqNo after recording it in gSvSeqSepNo.
 */
s16 SsVmGetSeqVol(s16 seqNo, u16 *volOut, u16 *vol2Out) {
    u8 *chan;
    s16 *seqNoPtr;

    chan = (u8 *)gSeqChannelTable[(u8)seqNo];
    do { seqNoPtr = &gSvSeqSepNo; } while (0);
    *seqNoPtr = seqNo;
    chan += ((seqNo & 0xFF00) >> 8) * 0xB0;
    *volOut = *(u16 *)(chan + 0x58);
    *vol2Out = *(u16 *)(chan + 0x5A);
    return *seqNoPtr;
}
