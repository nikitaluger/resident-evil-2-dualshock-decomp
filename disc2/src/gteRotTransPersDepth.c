/**
 * Transforms one vertex with the GTE (RTPS), writes the projected screen XY, the depth value and the
 * GTE flags through the out-pointers, and returns the ordering-table depth (SZ / 4). A small inlined
 * helper for 3D projection.
 */
s32 gteRotTransPersDepth(s32 *vertex, s32 *screenXY, s32 *depth, s32 *outFlags) {
    s32 flags;
    s32 sz;
    gte_ldv0(vertex);
    gte_nop();
    gte_rtps_b();
    gte_stsxy(screenXY);
    gte_stdp(depth);
    gte_getflg_v1(flags);
    gte_getsz0(sz);
    *outFlags = flags;
    return sz >> 2;
}
