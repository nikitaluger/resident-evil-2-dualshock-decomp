s32 spuGetVoiceVolume(s16);

/**
 * Validates an SPU voice index: for voices 0-23 it calls spuGetVoiceVolume and returns 0, otherwise it
 * returns -1.
 */
s32 spuCheckVoice(s16 voice) {
    if ((u16)voice < 0x18) {
        spuGetVoiceVolume(voice);
        return 0;
    }
    return -1;
}
