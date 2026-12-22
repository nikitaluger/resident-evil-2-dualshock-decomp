/**
 * Squares a vector with no shift via GTE SQR and stores the result.
 */
s32 *gteSquare0(s32 *in, s32 *out) {
    s32 *r;

    r = out;
    gte_ldlvl(in);
    gte_nop();
    gte_sqr0_b();
    gte_stlvnl_a1(r);
    return r;
}

/**
 * Squares a vector with 12-bit shift via GTE SQR and stores the result.
 */
s32 *gteSquare12(s32 *in, s32 *out) {
    s32 *r;

    r = out;
    gte_ldlvl(in);
    gte_nop();
    gte_sqr12_b();
    gte_stlvnl_a1(r);
    return r;
}
