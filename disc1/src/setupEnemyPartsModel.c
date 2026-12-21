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
    u8 pad0[0x107];
    u8 Parts_num;
    u8 pad1[0x198 - 0x108];
    PARTS_W *pSin_parts_ptr;
    u8 pad2[0x1A4 - 0x19C];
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

extern u32 *gTmdCopyBuffer;
extern PARTS_W *gPartsWork;
extern u32 *gPacketBuffer;

void mem_cpy(void *dst, void *src, s32 size);
void tmdSwapVectorXY(void *tmd_top);
void tmdSwapVectorXYZW(void *tmd_top);
void swapGt3UvPairs(void *tmd_top, void *p_top);
void swapGt4UvPairs(void *tmd_top, void *p_top);
u32 buildModelGt3Primitives(void *pMw, u32 *G_packet, u32 Flg);
u32 PresetObjectGT4_neo(void *pMw, u32 *G_packet, u32 Flg);

/**
 * Builds an enemy's part models: copies the first part's TMD into gTmdCopyBuffer, rebases the
 * remaining parts' TMD and primitive pointers onto that copy and fixes them up, then generates the
 * display packets for every part and writes the resulting TMD/packet pointers back into the enemy's
 * character parts.
 */
void setupEnemyPartsModel(ENEMY_WORK *pEm) {
    s32 remainingParts;
    s32 partCount;
    s32 firstPartIdx;
    u32 byte;
    u32 primOfs;
    u32 dstPtr;
    PARTS_W *pPart;
    PARTS_W *pWork;

    pWork = (PARTS_W *)gPartsWork;
    pPart = pEm->pSin_parts_ptr + 11;
    dstPtr = (u32)gTmdCopyBuffer;

    byte = (s32)((TMD_MEM *)pPart->pTmd)->ver_top - (s32)pPart->pTmd;
    pWork->pTmd = (u32 *)dstPtr;
    mem_cpy((void *)dstPtr, pPart->pTmd, byte);
    dstPtr += byte;

    byte = pPart->pTmd[-3] - ((s32)((TMD_MEM *)pPart->pTmd)->prim_top - (s32)&pPart->pTmd[-3]);
    mem_cpy((void *)dstPtr, ((TMD_MEM *)pPart->pTmd)->prim_top, byte);

    byte = (s32)pWork->pTmd - (s32)pPart->pTmd;
    primOfs = byte - ((s32)((TMD_MEM *)pPart->pTmd)->prim_top - (s32)((TMD_MEM *)pPart->pTmd)->ver_top);

    remainingParts = partCount = pPart->pTmd[-1] >> 1;
    firstPartIdx = pEm->Parts_num - partCount;
    pWork = (PARTS_W *)gPartsWork;
    pPart = pEm->pSin_parts_ptr + firstPartIdx;

    do {
        pWork->pTmd = pPart->pTmd + (byte >> 2);
        pWork->pTmd2 = pPart->pTmd2 + (byte >> 2);
        *(s32 *)&((TMD_MEM *)pWork->pTmd)->prim_top += primOfs;
        *(s32 *)&((TMD_MEM *)pWork->pTmd2)->prim_top += primOfs;
        pWork->pSuper = pPart->pSuper;
        pWork->pOya_parts = pPart->pOya_parts;
        tmdSwapVectorXY(pWork->pTmd);
        tmdSwapVectorXYZW(pWork->pTmd2);
        pPart++;
        pWork++;
    } while (--remainingParts);

    pWork = (PARTS_W *)gPartsWork;
    dstPtr = (u32)gPacketBuffer;
    do {
        dstPtr = buildModelGt3Primitives((void *)&pWork->Attribute, (u32 *)dstPtr, 0);
        dstPtr = PresetObjectGT4_neo((void *)&pWork->Attribute, (u32 *)dstPtr, 0);
        swapGt3UvPairs(pWork->pTmd, (void *)pWork->pPacket);
        swapGt4UvPairs(pWork->pTmd2, (void *)pWork->pPacket2);
        pWork->Poly_rgb = 0xF0A0A0;
        pWork++;
    } while (--partCount);

    pWork = (PARTS_W *)pEm->pM_char_ptr + 11;
    pPart = (PARTS_W *)gPartsWork;
    pWork->pTmd = pPart->pTmd;
    pWork->pTmd2 = pPart->pTmd2;
    pWork->pPacket = pPart->pPacket;
    pWork->pPacket2 = pPart->pPacket2;
}
