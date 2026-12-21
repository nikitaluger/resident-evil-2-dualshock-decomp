/**
 * libgte RotTransPers3: perspective-transforms three vertices with the GTE (RTPT), writing each
 * vertex's screen XY pair, the IR0 depth-cue factor and the FLAG register through the caller's
 * pointers, and returns SZ3 >> 2, the ordering-table depth of the last vertex.
 */
s32 rotTransPers3(void *v0, void *v1, void *v2, void *sxy0, void * volatile sxy1, void * volatile sxy2, void * volatile p, s32 * volatile flagOut) {
    s32 flg;
    s32 z;
    void *pSxy1;
    void *pSxy2;
    s32 *pP;
    s32 *pFlag;
    gte_ldv0(v0);
    gte_ldv1(v1);
    gte_ldv2(v2);
    gte_rtpt_wait();
    gte_ldarg_t0(pSxy1, sxy1);
    gte_ldarg_t1(pSxy2, sxy2);
    gte_ldarg_t2(pP, p);
    gte_ldarg_t3(pFlag, flagOut);
    gte_stsxy3(sxy0, pSxy1, pSxy2);
    gte_stdp(pP);
    gte_getflg_v1(flg);
    gte_getsz0(z);
    *pFlag = flg;
    return z >> 2;
}
