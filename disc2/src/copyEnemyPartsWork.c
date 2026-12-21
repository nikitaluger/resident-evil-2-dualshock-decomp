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

extern u32 *gWeaponParts;

void memCopyBytes(void *dst, void *src, s32 size);
u32 linkEnemyPartsWork(ENEMY_WORK *pEm, u32 Mem, u32 *kan, s32 flg);
void swapGt3TmdUv(void *tmd_top);
void swapGt4TmdUv(void *tmd_top);
void swapGt3PacketUv(void *tmd_top, void *p_top);
void swapGt4PacketUv(void *tmd_top, void *p_top);

/**
 * Copies an enemy's parts work and TMD geometry into a destination memory block,
 * relocates the TMD and packet pointers, swaps the texture UVs and relinks the
 * parts hierarchy. Returns the first free byte after the copied data.
 */
u32 copyEnemyPartsWork(ENEMY_WORK *enemy, u32 memTop) {
    PARTS_W *pSrcParts;
    PARTS_W *pDstParts;
    PARTS_W *pTmpParts;
    s32 partsCount;
    s32 uvCount;
    s32 size;
    s32 primDelta;
    u32 primEnd;

    enemy->pM_char_ptr = (u32 *)memTop;
    pDstParts = (PARTS_W *)memTop;
    pSrcParts = enemy->pSin_parts_ptr;

    partsCount = uvCount = enemy->Parts_num;

    memTop += partsCount * sizeof(PARTS_W);

    if (enemy->Id < 16) {
        gWeaponParts = (u32 *)memTop;
        memTop += 0xD70;
    }

    memCopyBytes(pDstParts, pSrcParts, partsCount * sizeof(PARTS_W));

    size = (s32)((TMD_MEM *)pSrcParts->pTmd)->ver_top - (s32)pSrcParts->pTmd;

    pDstParts->pTmd = (u32 *)memTop;
    memCopyBytes((void *)memTop, pSrcParts->pTmd, size);
    memTop += size;

    primEnd = 0xC + (u32)((TMD_MEM *)pSrcParts->pTmd)->prim_top;
    size = enemy->pTmd[-3] - (primEnd - (u32)enemy->pTmd);

    memCopyBytes((void *)memTop, ((TMD_MEM *)pSrcParts->pTmd)->prim_top, size);
    memTop += size;

    size = (s32)pDstParts->pTmd - (s32)pSrcParts->pTmd;
    primDelta = size - ((s32)((TMD_MEM *)pSrcParts->pTmd)->prim_top - (s32)((TMD_MEM *)pSrcParts->pTmd)->ver_top);

    do {
        pDstParts->pTmd = pSrcParts->pTmd + (size >> 2);
        pDstParts->pTmd2 = pSrcParts->pTmd2 + (size >> 2);
        *(s32 *)&((TMD_MEM *)pDstParts->pTmd)->prim_top += primDelta;
        *(s32 *)&((TMD_MEM *)pDstParts->pTmd2)->prim_top += primDelta;
        swapGt3TmdUv(pDstParts->pTmd);
        swapGt4TmdUv(pDstParts->pTmd2);
        pSrcParts++;
        pDstParts++;
    } while (--partsCount);

    pDstParts = (PARTS_W *)enemy->pM_char_ptr;
    pSrcParts = enemy->pSin_parts_ptr;

    enemy->pTmd = pDstParts->pTmd;
    pTmpParts = enemy->pSin_parts_ptr;
    enemy->pSin_parts_ptr = (PARTS_W *)enemy->pM_char_ptr;

    memTop = linkEnemyPartsWork(enemy, memTop, enemy->pKan_t_ptr, 0);

    enemy->pSin_parts_ptr = pTmpParts;
    enemy->pTmd = pSrcParts->pTmd;

    do {
        swapGt3PacketUv(pDstParts->pTmd, (void *)pDstParts->pPacket);
        swapGt4PacketUv(pDstParts->pTmd2, (void *)pDstParts->pPacket2);
        pDstParts->Poly_rgb = 0x807878;
        pDstParts++;
    } while (--uvCount);

    return memTop;
}
