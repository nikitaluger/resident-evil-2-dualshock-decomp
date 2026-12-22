s32 spuGetVoiceVolumeRaw(s32 voice, u16 *leftOut, u16 *rightOut);

/**
 * Reads a voice's raw SPU volume into the output pair when the voice index is valid.
 * Returns 0 on success, or -1 if the voice index is out of range.
 */
s32 getSpuVoiceVolumeRawChecked(s16 voice, u16 *leftOut, u16 *rightOut) {
    if ((u16)voice < 0x18) {
        spuGetVoiceVolumeRaw(voice, leftOut, rightOut);
        return 0;
    }
    return -1;
}
