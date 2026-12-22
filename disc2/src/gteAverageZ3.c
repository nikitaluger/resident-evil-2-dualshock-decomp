/**
 * Averages three screen-space Z values with the GTE and returns the ordering-table depth (OTZ).
 */
s32 gteAverageZ3(s32 arg0, s32 arg1, s32 arg2) {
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

s32 *gteSquare0(s32 *arg0, s32 *arg1) {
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
