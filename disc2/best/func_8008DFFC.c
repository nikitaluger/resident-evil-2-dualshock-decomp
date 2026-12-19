/* identical to func_8008E044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008DFFC(s32 *v, s32 *p1, s32 *p2, s32 *fp) {
    s32 flag;
    s32 sz;
    gte_ldv0(v);
    gte_nop();
    gte_rtps_b();
    gte_stsxy(p1);
    gte_stdp(p2);
    gte_getflg_v1(flag);
    gte_getsz0(sz);
    *fp = flag;
    return sz >> 2;
}
