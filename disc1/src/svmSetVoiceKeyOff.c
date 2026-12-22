extern u8 gSvmVoices[];
extern u8 gSvmVoiceVolL[];
extern u8 gSvmVoiceVolR[];
extern u16 gSvKeyOnMask0;
extern u16 gSvKeyOnMask1;
extern u16 gCurrentSvmVoice;
extern u16 gSvKeyOffMask0;
extern u16 gSvKeyOffMask1;

/**
 * Marks the current SPU voice for key-off: clears its voice state, sets the
 * key-off mask bit, and removes that bit from the key-on masks.
 */
void svmSetVoiceKeyOff(s32 arg0) {
    s32 bitLo;
    s32 bitHi;
    u16 voiceId;
    u32 voice;
    s32 offset;
    u16 keyOffLo;
    u16 keyOffHi;

    voice = gCurrentSvmVoice;
    voiceId = voice;
    if (voiceId < 0x10U) {
        bitLo = 1 << voiceId;
        bitHi = 0;
    } else {
        bitLo = 0;
        bitHi = 1 << (voiceId - 0x10);
        voiceId = voice;
    }
    offset = voiceId * 0x36;
    *(u8 *)(gSvmVoiceVolR + offset) = 0;
    keyOffLo = gSvKeyOffMask0;
    keyOffHi = gSvKeyOffMask1;
    *(s16 *)(gSvmVoiceVolL + offset) = 0;
    *(s16 *)(gSvmVoices + offset) = 0;
    gSvKeyOffMask0 = keyOffLo | bitLo;
    gSvKeyOffMask1 = keyOffHi | bitHi;
    gSvKeyOnMask0 &= ~gSvKeyOffMask0;
    gSvKeyOnMask1 &= ~gSvKeyOffMask1;
}
