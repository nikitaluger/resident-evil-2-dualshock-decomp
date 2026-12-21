typedef s32 M2C_UNK;
M2C_UNK SsVmSetSeqVol(s16, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK selectVoiceByKey(s16);
extern s32 gSsSeqOpenFlag;
extern s32 gSeqChannelTable[];
extern s16 gSeqChannelCount;

/** Closes sequence `seq`: silences its voices, clears its bit in gSsSeqOpenFlag and
 *  resets every channel slot (event pointers, volumes to 0x7F, timing state) to zero. */
void resetSeqChannels(s16 seq) {
    s32 ch;

    SsVmSetSeqVol(seq, 0, 0, 1);
    selectVoiceByKey(seq);
    gSsSeqOpenFlag &= ~(1 << seq);
    for (ch = 0; ch < gSeqChannelCount; ch++) {
        ((SeqChannel *)gSeqChannelTable[seq])[ch].flags = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].nextSeq = 0xFF;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].nextSep = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].volL = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].volR = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].vTimeL = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].vTimeR = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].volStep = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].unkAC = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].unkA8 = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].unkA4 = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].unk4E = 0;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].seqVol = 0x7F;
        ((SeqChannel *)gSeqChannelTable[seq])[ch].seqPan = 0x7F;
    }
}
