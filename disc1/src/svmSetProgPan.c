s32 svmVSetUp(s16 voiceId, s16 progNo);
extern u8 *gSvProgAtr;

/**
 * Sets an SVM program's pan value: sets up the voice, then writes the pan
 * into the program attribute table and returns it, or -1 on setup failure.
 */
s32 svmSetProgPan(s16 voiceId, s16 progNo, s32 pan) {
    s32 result;

    if (svmVSetUp(voiceId, progNo) == 0) {
        gSvProgAtr[progNo * 0x10 + 4] = pan;
        result = gSvProgAtr[progNo * 0x10 + 4];
    } else {
        result = -1;
    }
    return result;
}
