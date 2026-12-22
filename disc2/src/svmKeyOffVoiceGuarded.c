/* identical to func_8008064C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSeqUpdating;
extern s16 gSvmVoiceNo;
void svmKeyOffVoice(s32 arg0);

/* Guarded sequenced-voice key-off: if the sequencer is already updating, fails with -1; otherwise validates the voice number (0..23), keys the voice off, clears the update flag, returns 0 on success or -1 on failure. */ s16 svmKeyOffVoiceGuarded(s16 voice) {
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
