/* identical to func_800815D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void spuGetVoiceVolumeRaw(s16 arg0, s16 *arg1, s16 *arg2);

/**
 * Reads a SPU voice's left/right volume registers, scales them down by 129 for caller use, and returns
 * 0 for a valid voice index (0-23) or -1 when the voice is out of range.
 */
s16 spuGetVoiceVolumeScaled(s16 voice, s16 *leftVolOut, s16 *rightVolOut) {
    s16 leftRaw;
    s16 rightRaw;

    if (voice >= 0 && voice < 0x18) {
        spuGetVoiceVolumeRaw(voice, &leftRaw, &rightRaw);
        *leftVolOut = leftRaw / 129;
        *rightVolOut = rightRaw / 129;
        return 0;
    }
    return -1;
}
