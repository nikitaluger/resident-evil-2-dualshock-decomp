extern s32 gSndEvFlag;
extern s16 gSvCurVoice;
void svmSetVoiceKeyOff(s32 arg0);

s16 func_8008064C(s16 voice) {
    if (gSndEvFlag == 1) {
        return -1;
    }
    gSndEvFlag = 1;
    if (voice >= 0 && voice < 0x18) {
        gSvCurVoice = voice;
        svmSetVoiceKeyOff(0);
        gSndEvFlag = 0;
        return 0;
    }
    gSndEvFlag = 0;
    return -1;
}
