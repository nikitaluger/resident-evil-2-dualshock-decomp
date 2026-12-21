/**
 * libgte RotAverage3: perspective-transforms three vectors with RTPT, stores the three screen XY
 * pairs, the depth value (IR0) and the GTE flags, then returns the average Z (OTZ) computed by AVSZ3.
 */
s32 RotAverage3(void *arg0, void *arg1, void *arg2, void *arg3, void * volatile arg4, void * volatile arg5, void * volatile arg6, s32 * volatile arg7) {
    s32 flg;
    s32 otz;
    void *p0;
    void *p1;
    s32 *p2;
    s32 *p3;
    gte_ldv0(arg0);
    gte_ldv1(arg1);
    gte_ldv2(arg2);
    gte_rtpt_wait();
    gte_ldarg_t0(p0, arg4);
    gte_ldarg_t1(p1, arg5);
    gte_ldarg_t2(p2, arg6);
    gte_ldarg_t3(p3, arg7);
    gte_stsxy3(arg3, p0, p1);
    gte_getflg_t0(flg);
    gte_stdp(p2);
    *p3 = flg;
    gte_avsz3_b();
    gte_getotz(otz);
    return otz;
}
