extern s32 gSoundEventFlag;
extern s16 gCurrentSvmVoice;
void svmSetVoiceKeyOff(s32 arg0);

/* Sound voice key-off request: guarded by gSoundEventFlag; if free, sets gCurrentSvmVoice to voice, calls svmSetVoiceKeyOff(0), and returns 0, otherwise returns -1. Used to stop a playing sound voice. */ s16 svmRequestVoiceKeyOff(s16 voice) {
    if (gSoundEventFlag == 1) {
        return -1;
    }
    gSoundEventFlag = 1;
    if (voice >= 0 && voice < 0x18) {
        gCurrentSvmVoice = voice;
        svmSetVoiceKeyOff(0);
        gSoundEventFlag = 0;
        return 0;
    }
    gSoundEventFlag = 0;
    return -1;
}
