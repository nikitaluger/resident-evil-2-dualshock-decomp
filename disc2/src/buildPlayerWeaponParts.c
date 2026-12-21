/* identical to func_8002E548 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u32 *gWeaponTmdBuffer;
extern PARTS_W *gWeaponParts;
extern u32 *gWeaponPacketBuffer;

void memCopyBytes(void *dst, void *src, s32 size);
void swapGt3TmdUv(void *tmd_top);
void swapGt4TmdUv(void *tmd_top);
void swapGt3PacketUv(void *tmd_top, void *p_top);
void swapGt4PacketUv(void *tmd_top, void *p_top);
u32 buildGt3Packets(void *pMw, u32 *G_packet, u32 Flg);
u32 buildGt4Packets(void *pMw, u32 *G_packet, u32 Flg);

/**
 * Copies the weapon TMD into the weapon TMD buffer, relocates each weapon part's TMD and primitive
 * pointers, converts the parts into GT3/GT4 packets, and attaches the first weapon part to body part
 * 11 of the player's parts array.
 */
void buildPlayerWeaponParts(ENEMY_WORK *pModel) {
    s32 partCount;
    s32 weaponParts;
    s32 srcPartIndex;
    u32 copySize;
    u32 primDelta;
    u32 memPtr;
    PARTS_W *pSrcPart;
    PARTS_W *pWorkPart;

    pWorkPart = (PARTS_W *)gWeaponParts;
    pSrcPart = pModel->pSin_parts_ptr + 11;
    memPtr = (u32)gWeaponTmdBuffer;

    copySize = (s32)((TMD_MEM *)pSrcPart->pTmd)->ver_top - (s32)pSrcPart->pTmd;
    pWorkPart->pTmd = (u32 *)memPtr;
    memCopyBytes((void *)memPtr, pSrcPart->pTmd, copySize);
    memPtr += copySize;

    copySize = pSrcPart->pTmd[-3] - ((s32)((TMD_MEM *)pSrcPart->pTmd)->prim_top - (s32)&pSrcPart->pTmd[-3]);
    memCopyBytes((void *)memPtr, ((TMD_MEM *)pSrcPart->pTmd)->prim_top, copySize);

    copySize = (s32)pWorkPart->pTmd - (s32)pSrcPart->pTmd;
    primDelta = copySize - ((s32)((TMD_MEM *)pSrcPart->pTmd)->prim_top - (s32)((TMD_MEM *)pSrcPart->pTmd)->ver_top);

    partCount = weaponParts = pSrcPart->pTmd[-1] >> 1;
    srcPartIndex = pModel->Parts_num - weaponParts;
    pWorkPart = (PARTS_W *)gWeaponParts;
    pSrcPart = pModel->pSin_parts_ptr + srcPartIndex;

    do {
        pWorkPart->pTmd = pSrcPart->pTmd + (copySize >> 2);
        pWorkPart->pTmd2 = pSrcPart->pTmd2 + (copySize >> 2);
        *(s32 *)&((TMD_MEM *)pWorkPart->pTmd)->prim_top += primDelta;
        *(s32 *)&((TMD_MEM *)pWorkPart->pTmd2)->prim_top += primDelta;
        pWorkPart->pSuper = pSrcPart->pSuper;
        pWorkPart->pOya_parts = pSrcPart->pOya_parts;
        swapGt3TmdUv(pWorkPart->pTmd);
        swapGt4TmdUv(pWorkPart->pTmd2);
        pSrcPart++;
        pWorkPart++;
    } while (--partCount);

    pWorkPart = (PARTS_W *)gWeaponParts;
    memPtr = (u32)gWeaponPacketBuffer;
    do {
        memPtr = buildGt3Packets((void *)&pWorkPart->Attribute, (u32 *)memPtr, 0);
        memPtr = buildGt4Packets((void *)&pWorkPart->Attribute, (u32 *)memPtr, 0);
        swapGt3PacketUv(pWorkPart->pTmd, (void *)pWorkPart->pPacket);
        swapGt4PacketUv(pWorkPart->pTmd2, (void *)pWorkPart->pPacket2);
        pWorkPart->Poly_rgb = 0xF0A0A0;
        pWorkPart++;
    } while (--weaponParts);

    pWorkPart = (PARTS_W *)pModel->pM_char_ptr + 11;
    pSrcPart = (PARTS_W *)gWeaponParts;
    pWorkPart->pTmd = pSrcPart->pTmd;
    pWorkPart->pTmd2 = pSrcPart->pTmd2;
    pWorkPart->pPacket = pSrcPart->pPacket;
    pWorkPart->pPacket2 = pSrcPart->pPacket2;
}
