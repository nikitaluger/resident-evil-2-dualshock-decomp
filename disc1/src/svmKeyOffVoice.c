extern s16 gSpuVoices[];
extern s16 gSvmVoiceNote[];
extern s16 gSvmVoiceProg[];
extern s16 gSvmVoiceTone[];
extern s16 gSvmVoiceVabId[];
extern s16 gSvmVoiceAutoVol[];
extern s16 gSvmVoiceAutoPan[];
extern s32 gSoundEventFlag;
extern s16 gCurrentSvmVoice;

s32 svmKeyOffNoiseVoice(s32 arg0);
s32 svmSetVoiceKeyOff(s32 arg0);

/**
 * Keys off one SPU voice after checking that it holds the given VAB/program/tone/note,
 * silencing a matching noise voice through the noise path. Clears the voice's automatic
 * volume and pan and returns 0, or -1 when the sound engine is busy or the voice index
 * is out of range.
 */
s32 svmKeyOffVoice(s16 voice, s16 vabId, s16 prog, s16 tone, s32 note) {
    s32 voiceHalfOffset;
    s32 voiceHalfOffset2;

    if (gSoundEventFlag == 1) {
        return -1;
    }
    gSoundEventFlag = 1;
    if ((voice >= 0) && (voice < 0x18)) {
        voiceHalfOffset = voice * 0x1B;
        if ((gSvmVoiceVabId[voiceHalfOffset] == vabId) &&
            (gSvmVoiceProg[voiceHalfOffset] == prog) &&
            (gSvmVoiceTone[voiceHalfOffset] == tone) &&
            (gSvmVoiceNote[voiceHalfOffset] == (s16)note) &&
            (gSpuVoices[voiceHalfOffset] == 0xFF)) {
            svmKeyOffNoiseVoice((u8) voice);
        } else {
            gCurrentSvmVoice = voice;
            svmSetVoiceKeyOff(0);
        }
        voiceHalfOffset2 = voice * 0x1B;
        gSvmVoiceAutoPan[voiceHalfOffset2] = 0;
        gSvmVoiceAutoVol[voiceHalfOffset2] = 0;
        gSoundEventFlag = 0;
        return 0;
    }
    gSoundEventFlag = 0;
    return -1;
}
