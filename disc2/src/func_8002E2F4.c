/* identical to func_8002E2D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u32 *D_800D8CA0;

void func_800769B8(void *dst, void *src, s32 size);
u32 func_80028368(ENEMY_WORK *pEm, u32 Mem, u32 *kan, s32 flg);
void func_8002E1D0(void *tmd_top);
void func_8002E25C(void *tmd_top);
void func_8002E218(void *tmd_top, void *p_top);
void func_8002E2A4(void *tmd_top, void *p_top);

u32 func_8002E2F4(ENEMY_WORK *pEm, u32 Mem) {
    PARTS_W *pP_ptr;
    PARTS_W *pM_ptr;
    PARTS_W *pTmp;
    s32 parts_num;
    s32 i;
    s32 byte;
    s32 off0;
    u32 prim_end;

    pEm->pM_char_ptr = (u32 *)Mem;
    pM_ptr = (PARTS_W *)Mem;
    pP_ptr = pEm->pSin_parts_ptr;

    parts_num = i = pEm->Parts_num;

    Mem += parts_num * sizeof(PARTS_W);

    if (pEm->Id < 16) {
        D_800D8CA0 = (u32 *)Mem;
        Mem += 0xD70;
    }

    func_800769B8(pM_ptr, pP_ptr, parts_num * sizeof(PARTS_W));

    byte = (s32)((TMD_MEM *)pP_ptr->pTmd)->ver_top - (s32)pP_ptr->pTmd;

    pM_ptr->pTmd = (u32 *)Mem;
    func_800769B8((void *)Mem, pP_ptr->pTmd, byte);
    Mem += byte;

    prim_end = 0xC + (u32)((TMD_MEM *)pP_ptr->pTmd)->prim_top;
    byte = pEm->pTmd[-3] - (prim_end - (u32)pEm->pTmd);

    func_800769B8((void *)Mem, ((TMD_MEM *)pP_ptr->pTmd)->prim_top, byte);
    Mem += byte;

    byte = (s32)pM_ptr->pTmd - (s32)pP_ptr->pTmd;
    off0 = byte - ((s32)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (s32)((TMD_MEM *)pP_ptr->pTmd)->ver_top);

    do {
        pM_ptr->pTmd = pP_ptr->pTmd + (byte >> 2);
        pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);
        *(s32 *)&((TMD_MEM *)pM_ptr->pTmd)->prim_top += off0;
        *(s32 *)&((TMD_MEM *)pM_ptr->pTmd2)->prim_top += off0;
        func_8002E1D0(pM_ptr->pTmd);
        func_8002E25C(pM_ptr->pTmd2);
        pP_ptr++;
        pM_ptr++;
    } while (--parts_num);

    pM_ptr = (PARTS_W *)pEm->pM_char_ptr;
    pP_ptr = pEm->pSin_parts_ptr;

    pEm->pTmd = pM_ptr->pTmd;
    pTmp = pEm->pSin_parts_ptr;
    pEm->pSin_parts_ptr = (PARTS_W *)pEm->pM_char_ptr;

    Mem = func_80028368(pEm, Mem, pEm->pKan_t_ptr, 0);

    pEm->pSin_parts_ptr = pTmp;
    pEm->pTmd = pP_ptr->pTmd;

    do {
        func_8002E218(pM_ptr->pTmd, (void *)pM_ptr->pPacket);
        func_8002E2A4(pM_ptr->pTmd2, (void *)pM_ptr->pPacket2);
        pM_ptr->Poly_rgb = 0x807878;
        pM_ptr++;
    } while (--i);

    return Mem;
}
