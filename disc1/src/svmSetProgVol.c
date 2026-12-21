s32 svmVSetUp(s16 voiceId, s16 progNo);
extern u8 *gSvProgAtr;

/**
 * Sets an SVM program's volume: sets up the voice, then writes the volume
 * into the program attribute table and returns it, or -1 on setup failure.
 */
s32 svmSetProgVol(s16 voiceId, s16 progNo, s32 volume) {
    s32 result;

    if (svmVSetUp(voiceId, progNo) == 0) {
        gSvProgAtr[progNo * 0x10 + 1] = volume;
        result = gSvProgAtr[progNo * 0x10 + 1];
    } else {
        result = -1;
    }
    return result;
}
