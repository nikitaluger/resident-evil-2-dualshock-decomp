/**
 * libgte RotAverage4: perspective-transforms four vectors (three with RTPT, then
 * one with RTPS), stores each screen coordinate pair, ORs the two GTE flag reads
 * into *pFlag, writes the depth register to pDp and returns the average Z (OTZ).
 */
s32 RotAverage4(void *v0, void *v1, void *v2, void *v3, void * volatile sxy0, void * volatile sxy1, void * volatile sxy2, void * volatile sxy3, void * volatile pDp, s32 * volatile pFlag) {
    s32 flgRtpt;
    s32 flgRtps;
    s32 otz;
    void *p0;
    void *p1;
    s32 *p2;
    gte_ldv3(v0, v1, v2);
    gte_rtpt_wait();
    gte_ldarg_t0(p0, sxy0);
    gte_ldarg_t1(p1, sxy1);
    gte_ldarg_t2(p2, sxy2);
    gte_stsxy3(p0, p1, (void *)p2);
    gte_getflg_v1(flgRtpt);
    gte_ldv0(v3);
    gte_rtps_wait();
    gte_ldarg_t0(p0, sxy3);
    gte_ldarg_t1(p1, pDp);
    gte_ldarg_t2(p2, pFlag);
    gte_stsxy(p0);
    gte_getflg_t0(flgRtps);
    gte_stdp(p1);
    *p2 = flgRtps | flgRtpt;
    gte_avsz4_b();
    gte_getotz(otz);
    return otz;
}
