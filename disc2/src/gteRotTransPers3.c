/* adapted from similar verified C in func_8008E074 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */

/**
 * Rotates/transforms three vertices with RTPT, stores their screen XY coordinates and depth quotient,
 * writes the GTE flag, and returns the screen depth (SZ0 >> 2).
 */
s32 gteRotTransPers3(void *v0, void *v1, void *v2, void *sxy0, void * volatile sxy1, void * volatile sxy2, void * volatile depthQuotient, s32 * volatile flagOut) {
    s32 flag;
    s32 sz;
    void *q0;
    void *q1;
    s32 *q2;
    s32 *q3;
    gte_ldv0(v0);
    gte_ldv1(v1);
    gte_ldv2(v2);
    gte_rtpt_wait();
    gte_ldarg_t0(q0, sxy1);
    gte_ldarg_t1(q1, sxy2);
    gte_ldarg_t2(q2, depthQuotient);
    gte_ldarg_t3(q3, flagOut);
    gte_stsxy3(sxy0, q0, q1);
    gte_stdp(q2);
    gte_getflg_v1(flag);
    gte_getsz0(sz);
    *q3 = flag;
    return sz >> 2;
}
