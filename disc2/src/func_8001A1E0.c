/* identical to func_8001A1E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001A1E0(s32 *arg0, s32 arg1, s16 arg2) {
    s32 old;
    u32 sign;

    old = *arg0;
    sign = (old - arg1) & 0x80000000;

    if (sign != 0) {
        *arg0 = old + arg2;
    } else {
        *arg0 = old - arg2;
    }

    sign ^= (*arg0 - arg1) & 0x80000000;
    if (sign != 0) {
        *arg0 = arg1;
        return 1;
    }
    return 0;
}
