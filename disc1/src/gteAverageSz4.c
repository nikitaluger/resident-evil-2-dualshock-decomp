s32 gteAverageSz3(s32 arg0, s32 arg1, s32 arg2) {
    s32 result;
    gte_ldsz3(arg0, arg1, arg2);
    gte_avsz3_wait();
    gte_getotz(result);
    return result;
}

/**
 * Averages four GTE screen-Z values and returns the OTZ ordering-table depth.
 * Used for depth sorting of quads/polygons.
 */
s32 gteAverageSz4(s32 sz0, s32 sz1, s32 sz2, s32 sz3) {
    s32 otz;
    gte_ldsz4(sz0, sz1, sz2, sz3);
    gte_avsz4_wait();
    gte_getotz(otz);
    return otz;
}

s32 *gteLightSqr0(s32 *arg0, s32 *arg1) {
    gte_ldlvl(arg0);
    gte_sqr0_b();
    gte_stlvnl(arg1);
    return arg1;
}

s32 *gteLightSqr12(s32 *arg0, s32 *arg1) {
    gte_ldlvl(arg0);
    gte_sqr12_b();
    gte_stlvnl(arg1);
    return arg1;
}
