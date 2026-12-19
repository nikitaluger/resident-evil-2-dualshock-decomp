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

extern u32 *D_800CC198;
extern PARTS_W *D_800D8CA0;
extern u32 *D_800DF2EC;

void func_800769B8(void *dst, void *src, s32 size);
void func_8002E1D0(void *tmd_top);
void func_8002E25C(void *tmd_top);
void func_8002E218(void *tmd_top, void *p_top);
void func_8002E2A4(void *tmd_top, void *p_top);
u32 func_8002CBE0(void *pMw, u32 *G_packet, u32 Flg);
u32 func_8002CD40(void *pMw, u32 *G_packet, u32 Flg);

void func_8002E564(ENEMY_WORK *pEm) {
    s32 parts_num;
    s32 i;
    s32 Weapon_num;
    u32 byte;
    u32 off0;
    u32 Mem;
    PARTS_W *pP_ptr;
    PARTS_W *pM_ptr;

    pM_ptr = (PARTS_W *)D_800D8CA0;
    pP_ptr = pEm->pSin_parts_ptr + 11;
    Mem = (u32)D_800CC198;

    byte = (s32)((TMD_MEM *)pP_ptr->pTmd)->ver_top - (s32)pP_ptr->pTmd;
    pM_ptr->pTmd = (u32 *)Mem;
    func_800769B8((void *)Mem, pP_ptr->pTmd, byte);
    Mem += byte;

    byte = pP_ptr->pTmd[-3] - ((s32)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (s32)&pP_ptr->pTmd[-3]);
    func_800769B8((void *)Mem, ((TMD_MEM *)pP_ptr->pTmd)->prim_top, byte);

    byte = (s32)pM_ptr->pTmd - (s32)pP_ptr->pTmd;
    off0 = byte - ((s32)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (s32)((TMD_MEM *)pP_ptr->pTmd)->ver_top);

    parts_num = i = pP_ptr->pTmd[-1] >> 1;
    Weapon_num = pEm->Parts_num - i;
    pM_ptr = (PARTS_W *)D_800D8CA0;
    pP_ptr = pEm->pSin_parts_ptr + Weapon_num;

    do {
        pM_ptr->pTmd = pP_ptr->pTmd + (byte >> 2);
        pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);
        *(s32 *)&((TMD_MEM *)pM_ptr->pTmd)->prim_top += off0;
        *(s32 *)&((TMD_MEM *)pM_ptr->pTmd2)->prim_top += off0;
        pM_ptr->pSuper = pP_ptr->pSuper;
        pM_ptr->pOya_parts = pP_ptr->pOya_parts;
        func_8002E1D0(pM_ptr->pTmd);
        func_8002E25C(pM_ptr->pTmd2);
        pP_ptr++;
        pM_ptr++;
    } while (--parts_num);

    pM_ptr = (PARTS_W *)D_800D8CA0;
    Mem = (u32)D_800DF2EC;
    do {
        Mem = func_8002CBE0((void *)&pM_ptr->Attribute, (u32 *)Mem, 0);
        Mem = func_8002CD40((void *)&pM_ptr->Attribute, (u32 *)Mem, 0);
        func_8002E218(pM_ptr->pTmd, (void *)pM_ptr->pPacket);
        func_8002E2A4(pM_ptr->pTmd2, (void *)pM_ptr->pPacket2);
        pM_ptr->Poly_rgb = 0xF0A0A0;
        pM_ptr++;
    } while (--i);

    pM_ptr = (PARTS_W *)pEm->pM_char_ptr + 11;
    pP_ptr = (PARTS_W *)D_800D8CA0;
    pM_ptr->pTmd = pP_ptr->pTmd;
    pM_ptr->pTmd2 = pP_ptr->pTmd2;
    pM_ptr->pPacket = pP_ptr->pPacket;
    pM_ptr->pPacket2 = pP_ptr->pPacket2;
}
