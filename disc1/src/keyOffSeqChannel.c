extern s32 *gSeqChannelTable[];
void selectVoiceByKey(s16 key, s32 chKey);

/**
 * Handles a pending key-off for sequence `seq`'s channel `ch`: keys off the
 * SPU voice bound to the seq/channel key, clears the channel's key field at
 * +0x14 and clears flag bit 0x2 (see updateSeqChannelStates).
 */
void keyOffSeqChannel(s32 seq, s32 ch) {
    s32 *ppChan;
    s32 chKey;
    s32 chOfs;
    void *pCh;
    void *pCh2;
    s32 seqShift;
    s32 *pChanTbl;
    s16 chTrunc;

    seqShift = seq << 0x10;
    pChanTbl = gSeqChannelTable;
    ppChan = (s32 *)((seqShift >> 0xE) + (s32)pChanTbl);
    chTrunc = ch;
    chOfs = chTrunc * 0xB0;
    chKey = ch << 8;
    pCh = (void *)((u32)*ppChan + chOfs);
    selectVoiceByKey((s16)(seq | chKey), chKey);
    *(u8 *)((u8 *)pCh + 0x14) = 0;
    pCh2 = (void *)(chOfs + (u32)*ppChan);
    *(s32 *)((u8 *)pCh2 + 0x98) &= ~2;
}
