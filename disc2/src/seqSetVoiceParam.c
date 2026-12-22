s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *g_svmPg;

/**
 * Sets a voice parameter byte for a sequencer voice after validating the VAB program and tone.
 * Returns the stored value on success, or -1 if the voice setup is invalid.
 */
s32 seqSetVoiceParam(s16 program, s16 tone, s32 value) {
    s32 result;

    if (svmVSetUp(program, tone) == 0) {
        g_svmPg[tone * 0x10 + 1] = value;
        result = g_svmPg[tone * 0x10 + 1];
    } else {
        result = -1;
    }
    return result;
}
