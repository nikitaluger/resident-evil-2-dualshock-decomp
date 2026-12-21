void clearSvmAdsr2Bias();
void playVoiceById();
extern char gSeqTrackWork[];

/**
 * Initializes one sequence track: clears the track work entry's state flags,
 * assigns it a voice and resets its channel fields to their defaults.
 * seqId indexes the gSeqTrackWork pointer array and trackNo picks the
 * 0xB0-byte track entry; the voice id is seqId | (trackNo << 8).
 */
void startSeqTrack(s32 seqId, s16 trackNo) {
    s32 *ppTrackBase;
    s32 trackOfs;
    s32 ch;
    void *pEntry2;
    void *pEntry3;
    void *pEntry4;
    void *pTrack;
    void *pCh;
    void *pEntry5;
    void *pTrackCopy;
    char *seqWork;
    s32 temp;

    temp = (s32) (seqId << 0x10);
    seqWork = gSeqTrackWork;
    ppTrackBase = (temp >> 0xE) + seqWork;
    trackOfs = trackNo * 0xB0;
    pTrack = *ppTrackBase + trackOfs;
    *(s32*)((char*)pTrack + 0x98) &= ~1;
    pEntry2 = trackOfs + *ppTrackBase;
    *(s32*)((char*)pEntry2 + 0x98) &= ~2;
    pEntry3 = trackOfs + *ppTrackBase;
    *(s32*)((char*)pEntry3 + 0x98) &= ~8;
    pEntry4 = trackOfs + *ppTrackBase;
    *(s32*)((char*)pEntry4 + 0x98) &= ~0x400;
    pEntry5 = trackOfs + *ppTrackBase;
    *(s32*)((char*)pEntry5 + 0x98) |= 4;
    playVoiceById((s16) (seqId | (trackNo << 8)));
    clearSvmAdsr2Bias();
    ch = 0;
    pTrackCopy = pTrack;
    *(s8*)((char*)pTrack + 0x14) = 0;
    *(s32*)((char*)pTrack + 0x88) = 0;
    *(s8*)((char*)pTrack + 0x1C) = 0;
    *(s8*)((char*)pTrack + 0x18) = 0;
    *(s8*)((char*)pTrack + 0x19) = 0;
    *(s8*)((char*)pTrack + 0x1E) = 0;
    *(s8*)((char*)pTrack + 0x1A) = 0;
    *(s8*)((char*)pTrack + 0x1B) = 0;
    *(s8*)((char*)pTrack + 0x1F) = 0;
    *(s8*)((char*)pTrack + 0x17) = 0;
    *(s8*)((char*)pTrack + 0x21) = 0;
    *(s8*)((char*)pTrack + 0x1C) = 0;
    *(s8*)((char*)pTrack + 0x1D) = 0;
    *(s8*)((char*)pTrack + 0x15) = 0;
    *(s8*)((char*)pTrack + 0x16) = 0;
    *(s32*)((char*)pTrack + 0x90) = *(s32*)((char*)pTrack + 0x84);
    *(s32*)((char*)pTrack + 0x94) = *(s32*)((char*)pTrack + 0x8C);
    *(u16*)((char*)pTrack + 0x54) = *(u16*)((char*)pTrack + 0x56);
    *(s32*)((char*)pTrack + 0) = *(s32*)((char*)pTrack + 4);
    *(s32*)((char*)pTrack + 8) = *(s32*)((char*)pTrack + 4);
    do {
        pCh = (char*)pTrack + ch;
        *(s8*)((char*)pCh + 0x37) = ch;
        *(s8*)((char*)pCh + 0x27) = 0x40;
        ((s16*)pTrack)[ch + 0x30] = 0x7F;
        ch += 1;
    } while (ch < 0x10);
    *(s16*)((char*)pTrack + 0x5C) = 0x7F;
    *(s16*)((char*)pTrack + 0x5E) = 0x7F;
}
