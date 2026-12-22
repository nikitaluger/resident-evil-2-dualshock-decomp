s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *g_svmPg;

/**
 * Sets the pan parameter for a VAB program tone after validating the program and tone.
 * Returns the stored pan value on success, or -1 if the voice setup is invalid.
 */
s32 svmSetProgPan(s16 program, s16 tone, s32 pan) {
    s32 result;

    if (svmVSetUp(program, tone) == 0) {
        g_svmPg[tone * 0x10 + 4] = pan;
        result = g_svmPg[tone * 0x10 + 4];
    } else {
        result = -1;
    }
    return result;
}
