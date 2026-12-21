/* identical to func_8004B434 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} F434Vert;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} F434Vec6;

typedef struct {
    u8 pad0[0x2C];
    s32 lvl[3];
    u8 pad1[172 - 0x2C - 12];
} F434Entry;

/**
 * Interpolates enemy shape-animation vertex data for the current frame using GTE fixed-point blending,
 * writing blended vertices to the SA output buffer and blended positions to linked part slots.
 */
void interpolateEnemyShapeAnim(u8 *pEnemy, u8 *pSaWork) {
    u8 *pDstInfo;
    u8 *pHeader;
    u8 *q;
    u8 *pIndex;
    F434Vert *dst;
    u16 *pSrcA;
    u16 *pSrcB;
    u16 baseVec[3];
    u16 blendVec[6];
    u16 *pBlendVec;
    s32 i;
    s32 __repair_i_1;
    s32 weight;
    s32 invWeight;
    s32 field4;
    s32 count;
    u32 entryWord;

    pBlendVec = blendVec;
    pDstInfo = *(u8 **)(pSaWork + 8);
    i = *(s32 *)(pDstInfo + 4);
    pHeader = *(u8 **)(pSaWork + 0x88);
    dst = *(F434Vert **)pDstInfo;
    weight = *(u16 *)(pHeader + 0xC);
    field4 = *(s32 *)(pHeader + 4);
    pSrcA = (u16 *)(*(s32 *)pHeader + *(s32 *)(pEnemy + 0x1BC));
    invWeight = 0xFFF - weight;
    pSrcB = (u16 *)((u8 *)pSrcA + (field4 / 2) * 4);
    baseVec[0] = *pSrcA++;
    baseVec[1] = *pSrcA++;
    baseVec[2] = *pSrcA++;
    do {
        gte_lddp(invWeight);
        gte_ldsv(baseVec);
        gte_gpf12();
        blendVec[0] = *pSrcB++;
        blendVec[1] = *pSrcB++;
        blendVec[2] = *pSrcB++;
        gte_lddp(weight);
        gte_ldsv(pBlendVec);
        gte_gpl12();
        baseVec[0] = *pSrcA++;
        baseVec[1] = *pSrcA++;
        baseVec[2] = *pSrcA++;
        gte_stsv(dst);
        dst++;
        i--;
    } while (i != 0);
    dst = *(F434Vert **)(pEnemy + 0x1BC);
    q = *(u8 **)(pEnemy + 0x108);
    pSrcA = (u16 *)(*(s32 *)((u8 *)dst + 4) + (s32)dst);
    entryWord = (*(u16 *)q & 0xFFFC); q += entryWord;
    pSrcB = (u16 *)((u8 *)pSrcA + *(s32 *)((u8 *)dst + 8));
    dst = (F434Vert *)(*(u32 *)(q + (*(u8 *)(pSaWork + 0x78) << 2)));
    pIndex = q + ((u32)dst >> 16);
    __repair_i_1 = (u32)dst & 0xFFFF;
    count = __repair_i_1;
    dst = (F434Vert *)*(F434Entry **)(pEnemy + 0x198);
    while (count-- != 0) {
        baseVec[0] = ((F434Vec6 *)pSrcA)[*pIndex].x;
        baseVec[1] = ((F434Vec6 *)pSrcA)[*pIndex].y;
        baseVec[2] = ((F434Vec6 *)pSrcA)[*pIndex].z;
        gte_lddp(invWeight);
        gte_ldsv(baseVec);
        gte_gpf12();
        blendVec[0] = ((F434Vec6 *)pSrcB)[*pIndex].x;
        blendVec[1] = ((F434Vec6 *)pSrcB)[*pIndex].y;
        blendVec[2] = ((F434Vec6 *)pSrcB)[*pIndex].z;
        gte_lddp(weight);
        gte_ldsv(blendVec);
        gte_gpl12();
        gte_stlvl(((F434Entry *)dst)[*pIndex].lvl);
        pIndex++;
    }
}
