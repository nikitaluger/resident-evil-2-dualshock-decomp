/**
 * Squares a vector with no shift via GTE SQR, stores the result to the output
 * vector and returns the output pointer.
 */
s32 *gteSquareNoShift(s32 *src, s32 *dst) {
    s32 *result;

    result = dst;
    gte_ldlvl(src);
    gte_nop();
    gte_sqr0_b();
    gte_stlvnl_a1(result);
    return result;
}

s32 *func_8008DEE4(s32 *arg0, s32 *arg1) {
    s32 *r;

    r = arg1;
    gte_ldlvl(arg0);
    gte_nop();
    gte_sqr12_b();
    gte_stlvnl_a1(r);
    return r;
}
