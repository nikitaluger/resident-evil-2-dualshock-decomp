typedef struct {
    s16 seqSepNo;
    u8 pad[52];
} SvmVoice;

extern SvmVoice gSvmVoiceSeqSepNo[];
extern u8 gSvMaxVoice;
extern s16 gCurrentSvmVoice;
void svmSetVoiceKeyOff(s32 arg0);

/**
 * Finds the SPU voice whose seq/sep key equals `key` and keys it off:
 * records the voice in gCurrentSvmVoice, then calls svmSetVoiceKeyOff.
 * Only the first gSvMaxVoice entries of gSvmVoiceSeqSepNo are scanned.
 */
void selectVoiceByKey(s16 key) {
    u8 voiceIdx;

    voiceIdx = 0;
    if (gSvMaxVoice != 0) {
        do {
            if (gSvmVoiceSeqSepNo[voiceIdx].seqSepNo == key) {
                gCurrentSvmVoice = voiceIdx;
                svmSetVoiceKeyOff(0);
            }
            voiceIdx += 1;
        } while ((u32)(voiceIdx) < (u8)gSvMaxVoice);
    }
}
