/* identical to func_80080164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 gSvmVoice[];
extern s16 gSvmVoiceNote[];
extern s16 gSvmVoiceProg[];
extern s16 gSvmVoiceParamArg3[];
extern s16 gSvmVoiceVab[];
extern s16 gSvmVoiceClearFlag[];
extern s16 gSvmVoiceStatusFlag[];
extern s32 gSeqUpdating;
extern s16 gSvmVoiceNo;

s32 svmClearVoice(s32 arg0);
s32 svmKeyOffVoice(s32 arg0);

/* Allocates or updates an SVM voice entry: checks if the voice parameters match
 * an existing free slot, otherwise starts a new voice, then clears voice flags
 * and returns success/failure. */
s32 updateSvmVoiceSlot(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 voiceIdx;
    s32 voiceIdxB;

    if (gSeqUpdating == 1) {
        return -1;
    }
    gSeqUpdating = 1;
    if ((arg0 >= 0) && (arg0 < 0x18)) {
        voiceIdx = arg0 * 0x1B;
        if ((gSvmVoiceVab[voiceIdx] == arg1) &&
            (gSvmVoiceProg[voiceIdx] == arg2) &&
            (gSvmVoiceParamArg3[voiceIdx] == arg3) &&
            (gSvmVoiceNote[voiceIdx] == (s16)arg4) &&
            (gSvmVoice[voiceIdx] == 0xFF)) {
            svmClearVoice((u8) arg0);
        } else {
            gSvmVoiceNo = arg0;
            svmKeyOffVoice(0);
        }
        voiceIdxB = arg0 * 0x1B;
        gSvmVoiceStatusFlag[voiceIdxB] = 0;
        gSvmVoiceClearFlag[voiceIdxB] = 0;
        gSeqUpdating = 0;
        return 0;
    }
    gSeqUpdating = 0;
    return -1;
}
