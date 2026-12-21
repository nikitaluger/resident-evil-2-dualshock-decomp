s32 *gteLightSqr0(s32 *arg0, s32 *arg1) {
    s32 *r;

    r = arg1;
    gte_ldlvl(arg0);
    gte_nop();
    gte_sqr0_b();
    gte_stlvnl_a1(r);
    return r;
}

/* GTE light-level square root (sqr12): loads light level vector, computes the sqr12 root for two components, stores the result vector and returns its pointer. */ s32 *gteLightSqr12(s32 *arg0, s32 *arg1) {
    s32 *r;

    r = arg1;
    gte_ldlvl(arg0);
    gte_nop();
    gte_sqr12_b();
    gte_stlvnl_a1(r);
    return r;
}
