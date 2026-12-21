s32 SsVmSetSeqVol();
extern char gSeqChannelTable[];

/**
 * Sets a sequence channel's play mode: rewinds its read/next/loop pointers to the sequence start,
 * clears the loop and active flags, stores the repeat count, then either starts playback (mode 1: sets
 * the playing flag, resets the repeat counter and updates the sequence volume/pan) or marks the
 * channel stopped (mode 0).
 */
void setSeqChannelMode(s32 seqIdx, s16 chIdx, s32 modeArg, s8 repeatArg) {
    s32 seqShift;
    char *pChanTbl;
    s32 *ppChan;
    s32 modeMask;
    s32 chanOfs;
    void *pWork;
    void *pWorkA;
    void *pWorkB;
    void *pWorkC;
    void *pWorkD;

    seqShift = seqIdx << 0x10;
    pChanTbl = gSeqChannelTable;
    ppChan = (s32 *)((seqShift >> 0xE) + pChanTbl);
    chanOfs = chIdx * 0xB0;
    pWork = (void *)(*ppChan + chanOfs);
    *(s32 *)pWork = *(s32 *)((s8 *)pWork + 4);
    *(s32 *)((s8 *)pWork + 8) = *(s32 *)((s8 *)pWork + 4);
    *(s32 *)((s8 *)pWork + 0xC) = *(s32 *)((s8 *)pWork + 4);
    pWorkA = (void *)(chanOfs + *ppChan);
    *(s32 *)((s8 *)pWorkA + 0x98) &= ~0x200;
    modeMask = modeArg & 0xFF;
    pWorkB = (void *)(chanOfs + *ppChan);
    *(s32 *)((s8 *)pWorkB + 0x98) &= ~4;
    *(s8 *)((s8 *)pWork + 0x20) = repeatArg;
    if (modeMask == 1) {
        pWorkC = (void *)(chanOfs + *ppChan);
        *(s32 *)((s8 *)pWorkC + 0x98) |= 1;
        *(s8 *)((s8 *)pWork + 0x21) = 0;
        *(s8 *)((s8 *)pWork + 0x14) = 1;
        SsVmSetSeqVol((s16) (seqIdx | (chIdx << 8)), *(u16 *)((s8 *)pWork + 0x58), *(u16 *)((s8 *)pWork + 0x5A), 1);
        return;
    }
    if (modeMask == 0) {
        pWorkD = (void *)(chIdx * 0xB0 + *ppChan);
        *(s32 *)((s8 *)pWorkD + 0x98) |= 2;
    }
}
