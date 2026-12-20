void orthoNormalizeMatrixZX(void *arg0, void *arg1);

/**
 * Linearly interpolates matrix/vector components between two sources using the GTE
 * (fixed-point t in 0..0x1000) and stores the normalized result in dst.
 */
void gteLerpMatrix(void *srcA, void *srcB, void *dst, s32 t) {
    s32 invT;
    s16 tmp[3];
    s16 *pTmp;

    invT = 0x1000 - t;
    gte_lddp(invT);
    gte_ldsv(srcA);
    gte_gpf12();
    gte_lddp(t);
    gte_ldsv(srcB);
    gte_gpl12();
    gte_stsv(dst);
    gte_lddp(invT);
    gte_ldsv((u8 *)srcA + 8);
    gte_gpf12();
    gte_lddp(t);
    gte_ldsv((u8 *)srcB + 8);
    gte_gpl12();
    gte_stsv((u8 *)dst + 8);
    tmp[0] = *(u16 *)((u8 *)srcA + 6);
    tmp[1] = *(u16 *)((u8 *)srcA + 0xE);
    tmp[2] = *(u16 *)((u8 *)srcA + 0x10);
    gte_lddp(invT);
    pTmp = tmp;
    gte_ldsv(pTmp);
    gte_gpf12();
    tmp[0] = *(u16 *)((u8 *)srcB + 6);
    tmp[1] = *(u16 *)((u8 *)srcB + 0xE);
    tmp[2] = *(u16 *)((u8 *)srcB + 0x10);
    gte_lddp(t);
    gte_ldsv(pTmp);
    gte_gpl12();
    gte_stsv(pTmp);
    *(u16 *)((u8 *)dst + 6) = tmp[0];
    *(u16 *)((u8 *)dst + 0xE) = tmp[1];
    *(u16 *)((u8 *)dst + 0x10) = tmp[2];
    orthoNormalizeMatrixZX(dst, dst);
    tmp[0] = *(s32 *)((u8 *)srcA + 0x14);
    tmp[1] = *(s32 *)((u8 *)srcA + 0x18);
    tmp[2] = *(s32 *)((u8 *)srcA + 0x1C);
    gte_lddp(invT);
    gte_ldsv(pTmp);
    gte_gpf12();
    tmp[0] = *(s32 *)((u8 *)srcB + 0x14);
    tmp[1] = *(s32 *)((u8 *)srcB + 0x18);
    tmp[2] = *(s32 *)((u8 *)srcB + 0x1C);
    gte_lddp(t);
    gte_ldsv(pTmp);
    gte_gpl12();
    gte_stsv(pTmp);
    *(s32 *)((u8 *)dst + 0x14) = tmp[0];
    *(s32 *)((u8 *)dst + 0x18) = tmp[1];
    *(s32 *)((u8 *)dst + 0x1C) = tmp[2];
}
