/**
 * Performs a perspective transform on vector v0, storing screen XY, depth, and GTE flag; returns OTZ
 * (SZ0 >> 2).
 */
s32 RotTransPers(s32 *v0, s32 *sxy, s32 *p, s32 *flagp) {
    s32 flag;
    s32 sz;
    gte_ldv0(v0);
    gte_nop();
    gte_rtps_b();
    gte_stsxy(sxy);
    gte_stdp(p);
    gte_getflg_v1(flag);
    gte_getsz0(sz);
    *flagp = flag;
    return sz >> 2;
}
