extern s32 gSeqChannels[];
extern s16 gSeqCount;
extern s16 gSeqChannelCount;

/**
 * Initializes the sequencer channel table: points each sequence slot at its
 * block of 0xB0-byte channel states inside the given work area, then resets
 * every channel's stream position, volumes and event flags to their defaults.
 */
void initSeqChannels(s32 workBase, s16 seqCount, s16 channelsPerSeq) {
int __repair_literal;
char __repair_stack_padding[16];

    s32 seqIdx;
    s32 chanIdx;

    gSeqCount = seqCount;
    gSeqChannelCount = channelsPerSeq;
    seqIdx = 0;
__repair_literal = 0;

    if (seqCount > __repair_literal) {
        do {
            gSeqChannels[seqIdx] = workBase + ((seqIdx * channelsPerSeq) * 0xB0);
            seqIdx += 1;
        } while (seqIdx < seqCount);
    }
    seqIdx = 0;
    if (gSeqCount > 0) {
        do {
            chanIdx = 0;
            if (gSeqChannelCount > 0) {
                do {
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].flags = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].nextSeq = 0xFF;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].nextSep = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].volL = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].volR = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].vTimeL = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].vTimeR = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].volStep = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].unkAC = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].unkA8 = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].unkA4 = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].unk4E = 0;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].seqVol = 0x7F;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].seqPan = 0x7F;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].curVolL = 0x7F;
                    ((SeqChannel *)gSeqChannels[seqIdx])[chanIdx].curVolR = 0x7F;
                    chanIdx += 1;
                } while (chanIdx < gSeqChannelCount);
            }
            seqIdx += 1;
        } while (seqIdx < gSeqCount);
    }
}
