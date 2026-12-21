/* identical to func_8008064C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSeqUpdating;
extern s16 gSvmVoiceNo;
void svmKeyOffVoice(s32 arg0);

s16 func_80080604(s16 voice) {
    if (gSeqUpdating == 1) {
        return -1;
    }
    gSeqUpdating = 1;
    if (voice >= 0 && voice < 0x18) {
        gSvmVoiceNo = voice;
        svmKeyOffVoice(0);
        gSeqUpdating = 0;
        return 0;
    }
    gSeqUpdating = 0;
    return -1;
}
