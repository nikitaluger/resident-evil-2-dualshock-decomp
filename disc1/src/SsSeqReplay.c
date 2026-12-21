extern s32 *gSeqChannelTable[];

/**
 * Flags sequence `seq`'s channel `ch` for replay: when the channel's flags word (+0x98) has neither
 * the busy nor the stop bit (0x204, 0x100), clears bit 0x2 and sets 0x8 and 0x1. The BGM start and
 * pause paths reach it through seqReplayChannel.
 */
void SsSeqReplay(s32 seq, s16 ch) {
    s32 *ppChan;
    s32 flags;
    s32 chOfs;
    void *pCh;
    void *pCh2;
    void *pCh3;
    s32 seqShift;
    s32 *pChanTbl;

    seqShift = seq << 0x10;
    pChanTbl = gSeqChannelTable;
    ppChan = (s32 *)((seqShift >> 0xE) + (s32)pChanTbl);
    chOfs = ch * 0xB0;
    pCh = (void *)((u32)*ppChan + chOfs);
    flags = *(s32 *)((u8 *)pCh + 0x98);
    if (flags & 0x204) {
        goto end;
    }
    if (flags & 0x100) {
        goto end;
    }
    *(s32 *)((u8 *)pCh + 0x98) = flags & ~2;
    pCh2 = (void *)(chOfs + (u32)*ppChan);
    *(s32 *)((u8 *)pCh2 + 0x98) |= 8;
    pCh3 = (void *)(chOfs + (u32)*ppChan);
    *(s32 *)((u8 *)pCh3 + 0x98) |= 1;
end:
    ;
}
