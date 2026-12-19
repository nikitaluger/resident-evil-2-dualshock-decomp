/* identical to func_8008DF34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008DEEC(s32 arg0, s32 arg1, s32 arg2) {
    s32 result;
    gte_ldsz3(arg0, arg1, arg2);
    gte_avsz3_wait();
    gte_getotz(result);
    return result;
}

s32 func_8008DF54(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    gte_ldsz4(arg0, arg1, arg2, arg3);
    gte_avsz4_wait();
    gte_getotz(result);
    return result;
}

s32 *func_8008DF0C(s32 *arg0, s32 *arg1) {
    gte_ldlvl(arg0);
    gte_sqr0_b();
    gte_stlvnl(arg1);
    return arg1;
}

s32 *func_8008DEE4(s32 *arg0, s32 *arg1) {
    gte_ldlvl(arg0);
    gte_sqr12_b();
    gte_stlvnl(arg1);
    return arg1;
}
