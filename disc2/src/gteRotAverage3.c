/**
 * Transforms three vertices with RTPT and stores their screen XY coordinates,
 * depth quotient, and GTE flag, returning the average screen depth (OTZ).
 */
s32 gteRotAverage3(void *v0, void *v1, void *v2, void *sxy0, void * volatile sxy1, void * volatile sxy2, void * volatile depthQuotient, s32 * volatile flagOut) {
    s32 gteFlag;
    s32 otz;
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
    gte_getflg_t0(gteFlag);
    gte_stdp(q2);
    *q3 = gteFlag;
    gte_avsz3_b();
    gte_getotz(otz);
    return otz;
}
