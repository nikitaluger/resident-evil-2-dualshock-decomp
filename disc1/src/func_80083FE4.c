/* adapted from similar verified C in func_80083F1C (matched), with its names changed by decompdecomp */
s32 svmVSetUp(s16 arg0, s16 arg1);
extern u8 *gSvProgAtr;

s32 func_80083FE4(s16 arg0, s16 arg1, s32 arg2) {
    s32 var_v0;

    if (svmVSetUp(arg0, arg1) == 0) {
        gSvProgAtr[arg1 * 0x10 + 4] = arg2;
        var_v0 = gSvProgAtr[arg1 * 0x10 + 4];
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
