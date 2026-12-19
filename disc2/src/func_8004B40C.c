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

void func_8004B40C(u8 *pEm, u8 *pSa) {
    u8 *pDstInfo;
    u8 *pHdr;
    u8 *q;
    u8 *pIdx;
    F434Vert *dst;
    u16 *pSrcA;
    u16 *pSrcB;
    u16 tmpA[3];
    u16 tmpB[6];
    u16 *pTmpB;
    s32 i;
    s32 __repair_i_1;
    s32 w;
    s32 dw;
    s32 field4;
    s32 cnt;
    u32 entryWord;

    pTmpB = tmpB;
    pDstInfo = *(u8 **)(pSa + 8);
    i = *(s32 *)(pDstInfo + 4);
    pHdr = *(u8 **)(pSa + 0x88);
    dst = *(F434Vert **)pDstInfo;
    w = *(u16 *)(pHdr + 0xC);
    field4 = *(s32 *)(pHdr + 4);
    pSrcA = (u16 *)(*(s32 *)pHdr + *(s32 *)(pEm + 0x1BC));
    dw = 0xFFF - w;
    pSrcB = (u16 *)((u8 *)pSrcA + (field4 / 2) * 4);
    tmpA[0] = *pSrcA++;
    tmpA[1] = *pSrcA++;
    tmpA[2] = *pSrcA++;
    do {
        gte_lddp(dw);
        gte_ldsv(tmpA);
        gte_gpf12();
        tmpB[0] = *pSrcB++;
        tmpB[1] = *pSrcB++;
        tmpB[2] = *pSrcB++;
        gte_lddp(w);
        gte_ldsv(pTmpB);
        gte_gpl12();
        tmpA[0] = *pSrcA++;
        tmpA[1] = *pSrcA++;
        tmpA[2] = *pSrcA++;
        gte_stsv(dst);
        dst++;
        i--;
    } while (i != 0);
    dst = *(F434Vert **)(pEm + 0x1BC);
    q = *(u8 **)(pEm + 0x108);
    pSrcA = (u16 *)(*(s32 *)((u8 *)dst + 4) + (s32)dst);
    entryWord = (*(u16 *)q & 0xFFFC); q += entryWord;
    pSrcB = (u16 *)((u8 *)pSrcA + *(s32 *)((u8 *)dst + 8));
    dst = (F434Vert *)(*(u32 *)(q + (*(u8 *)(pSa + 0x78) << 2)));
    pIdx = q + ((u32)dst >> 16);
    __repair_i_1 = (u32)dst & 0xFFFF;
    cnt = __repair_i_1;
    dst = (F434Vert *)*(F434Entry **)(pEm + 0x198);
    while (cnt-- != 0) {
        tmpA[0] = ((F434Vec6 *)pSrcA)[*pIdx].x;
        tmpA[1] = ((F434Vec6 *)pSrcA)[*pIdx].y;
        tmpA[2] = ((F434Vec6 *)pSrcA)[*pIdx].z;
        gte_lddp(dw);
        gte_ldsv(tmpA);
        gte_gpf12();
        tmpB[0] = ((F434Vec6 *)pSrcB)[*pIdx].x;
        tmpB[1] = ((F434Vec6 *)pSrcB)[*pIdx].y;
        tmpB[2] = ((F434Vec6 *)pSrcB)[*pIdx].z;
        gte_lddp(w);
        gte_ldsv(tmpB);
        gte_gpl12();
        gte_stlvl(((F434Entry *)dst)[*pIdx].lvl);
        pIdx++;
    }
}
