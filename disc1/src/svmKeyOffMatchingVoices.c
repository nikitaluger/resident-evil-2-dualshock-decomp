void svmKeyOffNoiseVoice(u8 voiceNum);
s32 svmSetVoiceKeyOff(s32 arg0, s32 arg1);
extern char gSpuVoices[];
extern char gSvmVoiceNote[];
extern char gSvmVoiceSeqSepNo[];
extern char gSvmVoiceProg[];
extern char gSvmVoiceVabId[];
extern s16 gCurrentSvmVoice;
extern u8 gSvMaxVoice;

/**
 * Keys off every active SPU voice that matches a sequence separator, VAB id,
 * program and note, returning how many were released. Noise voices (VAG index
 * 0xFF) go through svmKeyOffNoiseVoice; other matching voices are recorded in
 * gCurrentSvmVoice and released with svmSetVoiceKeyOff.
 */
s32 svmKeyOffMatchingVoices(s32 seqSepNoIn, s32 vabIdIn, s32 progIn, s32 noteIn) {
    volatile u64 scratch;
    s16 seqSepNo;
    s16 vabId;
    s16 prog;
    s32 note;
    s32 voiceOffset;
    s32 voiceIndex;
    s32 keyedOffCount;
    u8 voiceNum;

    seqSepNo = seqSepNoIn;
    vabId = vabIdIn;
    prog = progIn;
    note = noteIn;

    voiceIndex = 0;
    keyedOffCount = 0;
    if (gSvMaxVoice != 0) {
        do {
            voiceNum = voiceIndex & 0xFF;
            voiceOffset = voiceNum * 0x36;
            if ((*(s16 *)(gSvmVoiceNote + voiceOffset) == (note & 0xFFFF)) && (*(s16 *)(gSvmVoiceProg + voiceOffset) == prog) && (*(s16 *)(gSvmVoiceSeqSepNo + voiceOffset) == seqSepNo) && (*(s16 *)(gSvmVoiceVabId + voiceOffset) == vabId)) {
                if (*(s16 *)(gSpuVoices + voiceOffset) == 0xFF) {
                    keyedOffCount += 1;
                    svmKeyOffNoiseVoice(voiceNum);
                    voiceIndex += 1;
                } else {
                    gCurrentSvmVoice = voiceIndex & 0xFF;
                    svmSetVoiceKeyOff(0, voiceOffset);
                    keyedOffCount += 1;
                    goto block_9;
                }
            } else {
block_9:
                voiceIndex += 1;
            }
        } while ((u32) ((voiceOffset = voiceIndex) & 0xFF) < (u8) gSvMaxVoice);
    }
    return keyedOffCount;
}
