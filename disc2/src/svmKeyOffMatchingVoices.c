extern u8 g_svmMaxVoice;
void svmClearVoice(u8 arg0);
s32 svmKeyOffVoice(s32 arg0, s32 arg1);
extern char gSvmVoice[];
extern char gSvmVoiceNote[];
extern char gSvmVoiceSep[];
extern char gSvmVoiceProg[];
extern char gSvmVoiceVab[];
extern s16 gSvmVoiceNo;
extern u8 g_svmMaxVoice;

/**
 * Keys off every allocated voice that matches a (sequence/SEP, VAB, program,
 * note) tuple.  A matching voice in the free list is just cleared; an active one
 * is selected in gSvmVoiceNo and keyed off.  Returns how many voices it handled.
 */
s32 svmKeyOffMatchingVoices(s32 seqSep_in, s32 vabId_in, s32 prog_in, s32 note_in) {
    volatile u64 scratch;
    s16 seqSep;
    s16 vabId;
    s16 prog;
    s32 note;
    s32 voiceOfs;
    s32 voiceIdx;
    s32 count;
    u8 voiceNo;
    seqSep = seqSep_in;
    vabId = vabId_in;
    prog = prog_in;
    note = note_in;

    voiceIdx = 0;
    count = 0;
    if (g_svmMaxVoice != 0) {
        do {
            voiceNo = voiceIdx & 0xFF;
            voiceOfs = voiceNo * 0x36;
            if ((*(s16 *)(gSvmVoiceNote + voiceOfs) == (note & 0xFFFF)) && (*(s16 *)(gSvmVoiceProg + voiceOfs) == prog) && (*(s16 *)(gSvmVoiceSep + voiceOfs) == seqSep) && (*(s16 *)(gSvmVoiceVab + voiceOfs) == vabId)) {
                if (*(s16 *)(gSvmVoice + voiceOfs) == 0xFF) {
                    count += 1;
                    svmClearVoice(voiceNo);
                    voiceIdx += 1;
                } else {
                    gSvmVoiceNo = voiceIdx & 0xFF;
                    svmKeyOffVoice(0, voiceOfs);
                    count += 1;
                    goto block_9;
                }
            } else {
block_9:
                voiceIdx += 1;
            }
        } while ((u32) ((voiceOfs = voiceIdx) & 0xFF) < (u8) g_svmMaxVoice);
    }
    return count;
}
