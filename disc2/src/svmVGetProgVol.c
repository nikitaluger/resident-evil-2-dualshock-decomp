/* identical to func_80083F90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *g_svmPg;

/**
 * Returns the programmed volume byte for a voice program/tone after SVM setup, or -1 if setup fails.
 */
s32 svmVGetProgVol(s16 program, s16 tone) {
    s32 result;

    if (svmVSetUp(program, tone) == 0) {
        result = g_svmPg[tone * 0x10 + 1];
    } else {
        result = -1;
    }
    return result;
}
