s32 gteProject4Points(void *p0, void *p1, void *p2, void *p3, void * volatile out0, void * volatile out1, void * volatile out2, void * volatile out3, void * volatile flagOut, s32 * volatile depthOut) {
    s32 flags1;
    s32 flags2;
    s32 otz;
    void *q0;
    void *q1;
    s32 *q2;
    gte_ldv3(p0, p1, p2);
    gte_rtpt_wait();
    gte_ldarg_t0(q0, out0);
    gte_ldarg_t1(q1, out1);
    gte_ldarg_t2(q2, out2);
    gte_stsxy3(q0, q1, (void *)q2);
    gte_getflg_v1(flags1);
    gte_ldv0(p3);
    gte_rtps_wait();
    gte_ldarg_t0(q0, out3);
    gte_ldarg_t1(q1, flagOut);
    gte_ldarg_t2(q2, depthOut);
    gte_stsxy(q0);
    gte_getflg_t0(flags2);
    gte_stdp(q1);
    *q2 = flags2 | flags1;
    gte_avsz4_b();
    gte_getotz(otz);
    return otz;
}
