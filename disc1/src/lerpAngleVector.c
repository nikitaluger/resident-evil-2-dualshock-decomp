/**
 * Interpolates a 12-bit angle vector: masks the source angles, wraps each destination angle to
 * within half a turn of the source, then blends source and destination by weight with the GTE
 * (GPF12/GPL12) and stores the result in pOut.
 */
void lerpAngleVector(void *pSrc, void *pDst, void *pOut, s32 weight) {
    void * vSrc;
    s16 *pDstW;
    s32 invWeight;
    s32 dx;
    s32 dy;
    s32 dz;
    /*__repair_chain_scope*/do { dx = weight;
    vSrc = pSrc; } while (0);
    pSrc = 0;

    pDstW = pDst;
    *(u32 *) vSrc &= 0x0FFF0FFF;
    *(u16 *) ((u8 *) vSrc + 4) &= 0xFFF;
    /*__repair_chain_scope*/{ invWeight = 0x1000 - dx; }
    gte_lddp(invWeight);
    gte_ldsv(vSrc);
    dx = *(s16 *) pDstW - *(s16 *) vSrc + 0x800;
    dy = *(s16 *) ((u8 *) pDstW + 2) - *(s16 *) ((u8 *) vSrc + 2) + 0x800;
    dz = *(s16 *) ((u8 *) pDstW + 4) - *(s16 *) ((u8 *) vSrc + 4) + 0x800;
    if ((u32) dx >= 0x1001U) {
        s32 angle;
        s32 angleAdj;
        angle = *(s16 *) pDstW;
        if (dx & 0x8000) {
            angleAdj = angle + 0x1000;
        } else {
            angleAdj = angle - 0x1000;
        }
        *(s16 *) pDstW = angleAdj;
    }
    if ((u32) dy >= 0x1001U) {
        s32 angle;
        s32 angleAdj;
        angle = *(s16 *) ((u8 *) pDstW + 2);
        if (dy & 0x8000) {
            angleAdj = angle + 0x1000;
        } else {
            angleAdj = angle - 0x1000;
        }
        *(s16 *) ((u8 *) pDstW + 2) = angleAdj;
    }
    if ((u32) dz >= 0x1001U) {
        s32 angle;
        s32 angleAdj;
        angle = *(s16 *) ((u8 *) pDstW + 4);
        if (dz & 0x8000) {
            angleAdj = angle + 0x1000;
        } else {
            angleAdj = angle - 0x1000;
        }
        *(s16 *) ((u8 *) pDstW + 4) = angleAdj;
    }
    gte_gpf12_b();
    gte_lddp(weight);
    gte_ldsv(pDstW);
    gte_gpl12();
    gte_stsv(pOut);
}
