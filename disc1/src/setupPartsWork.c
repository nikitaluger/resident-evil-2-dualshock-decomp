typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s32 Pos_x, Pos_y, Pos_z;
    s16 Old_x, Old_y, Old_z, Old_x2, Old_y2, Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x, Cdir_y, Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 Parts_no, Timer1, Timer2, Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x14 - 9];
    u32 *pTmd;
    u8 pad2[0x107 - 0x18];
    u8 Parts_num;
    u32 *pKan_t_ptr;
    u8 pad3[0x198 - 0x10C];
    PARTS_W *pSin_parts_ptr;
    u8 pad4[0x1A4 - 0x19C];
    u32 *pM_char_ptr;
} ENEMY_WORK;

typedef struct {
    u32 *ver_top;
    u32 n_ver;
    u32 *nor_top;
    u32 n_nor;
    u32 *prim_top;
    u32 n_poly;
} TMD_MEM;

extern u32 *gPartsWork;

void mem_cpy(void *dst, void *src, s32 size);
u32 linkPartsWork(ENEMY_WORK *pEm, u32 Mem, u32 *kan, s32 flg);
void tmdSwapVectorXY(void *tmd_top);
void tmdSwapVectorXYZW(void *tmd_top);
void swapGt3UvPairs(void *tmd_top, void *p_top);
void swapGt4UvPairs(void *tmd_top, void *p_top);

/**
 * Enemy spawn helper: copies the enemy's parts work array and TMD model data into the allocated work
 * block, patches each part's TMD/packet pointers, relinks the parts against the KAN skeleton, restores
 * the original pointers and resets the parts' polygon colours. Returns the updated arena top.
 */
u32 setupPartsWork(ENEMY_WORK *pEm, u32 Mem) {
    PARTS_W *pSrc;
    PARTS_W *pDst;
    PARTS_W *pSaved;
    s32 partCount;
    s32 i;
    s32 chunkSize;
    s32 primDelta;
    u32 primEnd;

    pEm->pM_char_ptr = (u32 *)Mem;
    pDst = (PARTS_W *)Mem;
    pSrc = pEm->pSin_parts_ptr;

    partCount = i = pEm->Parts_num;

    Mem += partCount * sizeof(PARTS_W);

    if (pEm->Id < 16) {
        gPartsWork = (u32 *)Mem;
        Mem += 0xD70;
    }

    mem_cpy(pDst, pSrc, partCount * sizeof(PARTS_W));

    chunkSize = (s32)((TMD_MEM *)pSrc->pTmd)->ver_top - (s32)pSrc->pTmd;

    pDst->pTmd = (u32 *)Mem;
    mem_cpy((void *)Mem, pSrc->pTmd, chunkSize);
    Mem += chunkSize;

    primEnd = 0xC + (u32)((TMD_MEM *)pSrc->pTmd)->prim_top;
    chunkSize = pEm->pTmd[-3] - (primEnd - (u32)pEm->pTmd);

    mem_cpy((void *)Mem, ((TMD_MEM *)pSrc->pTmd)->prim_top, chunkSize);
    Mem += chunkSize;

    chunkSize = (s32)pDst->pTmd - (s32)pSrc->pTmd;
    primDelta = chunkSize - ((s32)((TMD_MEM *)pSrc->pTmd)->prim_top - (s32)((TMD_MEM *)pSrc->pTmd)->ver_top);

    do {
        pDst->pTmd = pSrc->pTmd + (chunkSize >> 2);
        pDst->pTmd2 = pSrc->pTmd2 + (chunkSize >> 2);
        *(s32 *)&((TMD_MEM *)pDst->pTmd)->prim_top += primDelta;
        *(s32 *)&((TMD_MEM *)pDst->pTmd2)->prim_top += primDelta;
        tmdSwapVectorXY(pDst->pTmd);
        tmdSwapVectorXYZW(pDst->pTmd2);
        pSrc++;
        pDst++;
    } while (--partCount);

    pDst = (PARTS_W *)pEm->pM_char_ptr;
    pSrc = pEm->pSin_parts_ptr;

    pEm->pTmd = pDst->pTmd;
    pSaved = pEm->pSin_parts_ptr;
    pEm->pSin_parts_ptr = (PARTS_W *)pEm->pM_char_ptr;

    Mem = linkPartsWork(pEm, Mem, pEm->pKan_t_ptr, 0);

    pEm->pSin_parts_ptr = pSaved;
    pEm->pTmd = pSrc->pTmd;

    do {
        swapGt3UvPairs(pDst->pTmd, (void *)pDst->pPacket);
        swapGt4UvPairs(pDst->pTmd2, (void *)pDst->pPacket2);
        pDst->Poly_rgb = 0x807878;
        pDst++;
    } while (--i);

    return Mem;
}
