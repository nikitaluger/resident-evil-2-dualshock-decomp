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
 * Interpolates SA vertex data between two source frames using GTE fixed-point blending, then applies
 * the blended results to indexed destination vertices.
 */
void interpolateSaVertexBlend(u8 *em, u8 *sa) {
    u8 *dstInfo;
    u8 *blendHdr;
    u8 *seqPtr;
    u8 *indexPtr;
    F434Vert *dstVert;
    u16 *srcA;
    u16 *srcB;
    u16 vertA[3];
    u16 vertB[6];
    u16 *pVertB;
    s32 count;
    s32 __repair_i_1;
    s32 weight;
    s32 invWeight;
    s32 stride;
    s32 indexCount;
    u32 entryOffset;

    pVertB = vertB;
    dstInfo = *(u8 **)(sa + 8);
    count = *(s32 *)(dstInfo + 4);
    blendHdr = *(u8 **)(sa + 0x88);
    dstVert = *(F434Vert **)dstInfo;
    weight = *(u16 *)(blendHdr + 0xC);
    stride = *(s32 *)(blendHdr + 4);
    srcA = (u16 *)(*(s32 *)blendHdr + *(s32 *)(em + 0x1BC));
    invWeight = 0xFFF - weight;
    srcB = (u16 *)((u8 *)srcA + (stride / 2) * 4);
    vertA[0] = *srcA++;
    vertA[1] = *srcA++;
    vertA[2] = *srcA++;
    do {
        gte_lddp(invWeight);
        gte_ldsv(vertA);
        gte_gpf12();
        vertB[0] = *srcB++;
        vertB[1] = *srcB++;
        vertB[2] = *srcB++;
        gte_lddp(weight);
        gte_ldsv(pVertB);
        gte_gpl12();
        vertA[0] = *srcA++;
        vertA[1] = *srcA++;
        vertA[2] = *srcA++;
        gte_stsv(dstVert);
        dstVert++;
        count--;
    } while (count != 0);
    dstVert = *(F434Vert **)(em + 0x1BC);
    seqPtr = *(u8 **)(em + 0x108);
    srcA = (u16 *)(*(s32 *)((u8 *)dstVert + 4) + (s32)dstVert);
    entryOffset = (*(u16 *)seqPtr & 0xFFFC); seqPtr += entryOffset;
    srcB = (u16 *)((u8 *)srcA + *(s32 *)((u8 *)dstVert + 8));
    dstVert = (F434Vert *)(*(u32 *)(seqPtr + (*(u8 *)(sa + 0x78) << 2)));
    indexPtr = seqPtr + ((u32)dstVert >> 16);
    __repair_i_1 = (u32)dstVert & 0xFFFF;
    indexCount = __repair_i_1;
    dstVert = (F434Vert *)*(F434Entry **)(em + 0x198);
    while (indexCount-- != 0) {
        vertA[0] = ((F434Vec6 *)srcA)[*indexPtr].x;
        vertA[1] = ((F434Vec6 *)srcA)[*indexPtr].y;
        vertA[2] = ((F434Vec6 *)srcA)[*indexPtr].z;
        gte_lddp(invWeight);
        gte_ldsv(vertA);
        gte_gpf12();
        vertB[0] = ((F434Vec6 *)srcB)[*indexPtr].x;
        vertB[1] = ((F434Vec6 *)srcB)[*indexPtr].y;
        vertB[2] = ((F434Vec6 *)srcB)[*indexPtr].z;
        gte_lddp(weight);
        gte_ldsv(vertB);
        gte_gpl12();
        gte_stlvl(((F434Entry *)dstVert)[*indexPtr].lvl);
        indexPtr++;
    }
}
