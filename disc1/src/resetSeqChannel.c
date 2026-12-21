void resetSvDamper();
void selectVoiceByKey();
extern char gSeqChannelTable[];
/**
 * Resets one sequence channel: clears its flag bits, reselects the channel's voice, resets its stream
 * pointers and status bytes, and reinitialises the 16 voice volumes to 0x7F.
 */
void resetSeqChannel(s32 seqNo, s16 channel) {
    s32 *ppChan;
    s32 chanOfs;
    s32 voice;
    void *pChanB;
    void *pChanC;
    void *pChanD;
    void *pChan;
    void *pVoice;
    void *pChanE;
    void *voiceBase;
    char *chanTable;
    s32 seqIndex;

    seqIndex = (s32) (seqNo << 0x10);
    chanTable = gSeqChannelTable;
    ppChan = (seqIndex >> 0xE) + chanTable;
    chanOfs = channel * 0xB0;
    pChan = *ppChan + chanOfs;
    *(s32*)((char*)pChan + 0x98) &= ~1;
    pChanB = chanOfs + *ppChan;
    *(s32*)((char*)pChanB + 0x98) &= ~2;
    pChanC = chanOfs + *ppChan;
    *(s32*)((char*)pChanC + 0x98) &= ~8;
    pChanD = chanOfs + *ppChan;
    *(s32*)((char*)pChanD + 0x98) &= ~0x400;
    pChanE = chanOfs + *ppChan;
    *(s32*)((char*)pChanE + 0x98) |= 4;
    selectVoiceByKey((s16) (seqNo | (channel << 8)));
    resetSvDamper();
    voice = 0;
    voiceBase = pChan;
    *(s8*)((char*)pChan + 0x14) = 0;
    *(s32*)((char*)pChan + 0x88) = 0;
    *(s8*)((char*)pChan + 0x1C) = 0;
    *(s8*)((char*)pChan + 0x18) = 0;
    *(s8*)((char*)pChan + 0x19) = 0;
    *(s8*)((char*)pChan + 0x1E) = 0;
    *(s8*)((char*)pChan + 0x1A) = 0;
    *(s8*)((char*)pChan + 0x1B) = 0;
    *(s8*)((char*)pChan + 0x1F) = 0;
    *(s8*)((char*)pChan + 0x17) = 0;
    *(s8*)((char*)pChan + 0x21) = 0;
    *(s8*)((char*)pChan + 0x1C) = 0;
    *(s8*)((char*)pChan + 0x1D) = 0;
    *(s8*)((char*)pChan + 0x15) = 0;
    *(s8*)((char*)pChan + 0x16) = 0;
    *(s32*)((char*)pChan + 0x90) = *(s32*)((char*)pChan + 0x84);
    *(s32*)((char*)pChan + 0x94) = *(s32*)((char*)pChan + 0x8C);
    *(u16*)((char*)pChan + 0x54) = *(u16*)((char*)pChan + 0x56);
    *(s32*)((char*)pChan + 0) = *(s32*)((char*)pChan + 4);
    *(s32*)((char*)pChan + 8) = *(s32*)((char*)pChan + 4);
    do {
        pVoice = (char*)pChan + voice;
        *(s8*)((char*)pVoice + 0x37) = voice;
        *(s8*)((char*)pVoice + 0x27) = 0x40;
        ((s16*)pChan)[voice + 0x30] = 0x7F;
        voice += 1;
    } while (voice < 0x10);
    *(s16*)((char*)pChan + 0x5C) = 0x7F;
    *(s16*)((char*)pChan + 0x5E) = 0x7F;
}
