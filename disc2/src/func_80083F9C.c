/* identical to func_80083FE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* adapted from similar verified C in func_80083F1C (matched), with its names changed by decompdecomp */
s32 func_80084D60(s16 arg0, s16 arg1);
extern u8 *D_800D77F0;

s32 func_80083F9C(s16 arg0, s16 arg1, s32 arg2) {
    s32 var_v0;

    if (func_80084D60(arg0, arg1) == 0) {
        D_800D77F0[arg1 * 0x10 + 4] = arg2;
        var_v0 = D_800D77F0[arg1 * 0x10 + 4];
    } else {
        var_v0 = -1;
    }
    return var_v0;
}
