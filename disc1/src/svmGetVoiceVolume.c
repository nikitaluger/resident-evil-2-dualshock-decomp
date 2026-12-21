void spuGetVoiceVolume(s16 arg0, s16 *arg1, s16 *arg2);

/**
 * Reads a voice's SPU volume and returns it scaled to MIDI range (0-127) in the two output pointers.
 * Returns 0 on success, or -1 when the voice number is outside 0-0x17.
 */
s16 svmGetVoiceVolume(s16 voice, s16 *voll, s16 *volr) {
    s16 spuVolL;
    s16 spuVolR;

    if (voice >= 0 && voice < 0x18) {
        spuGetVoiceVolume(voice, &spuVolL, &spuVolR);
        *voll = spuVolL / 129;
        *volr = spuVolR / 129;
        return 0;
    }
    return -1;
}
