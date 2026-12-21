/* identical to func_80083F1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *g_svmPg;

s32 seqSetVoiceParam(s16 arg0, s16 arg1, s32 arg2) {
    s32 var_v0;

    if (svmVSetUp(arg0, arg1) == 0) {
        g_svmPg[arg1 * 0x10 + 1] = arg2;
        var_v0 = g_svmPg[arg1 * 0x10 + 1];
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
