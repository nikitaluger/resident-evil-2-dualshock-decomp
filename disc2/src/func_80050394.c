/* identical to func_800503BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80050394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (s32) (arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    return var_a0;
}


