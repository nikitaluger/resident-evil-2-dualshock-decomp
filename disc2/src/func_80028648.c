/* identical to func_80028648 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 Be_flg;
    s32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    u8 padM[2];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Old_x2;
    s16 Old_y2;
    s16 Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 pad78[0x1C];
    u8 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    s32 Be_flg;
    u8 pad04[0x20];
    MATRIX M;
    u8 pad44[0x3C];
    u32 *pSuper;
    u8 pad84[0x83];
    u8 Parts_num;
    u8 *pKan_t_ptr;
    u8 pad10C[0x10];
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    u8 pad144[0x54];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

extern MATRIX D_8009DB00;

void func_80028648(ENEMY_WORK *pEm) {
    volatile s32 Rsv[30];
    u16 *pPos;
    PARTS_W *pCur;
    u32 n;

    (void)Rsv;

    n = pEm->Parts_num;
    pPos = &((u16 *)pEm->pKan_t_ptr)[4];
    pCur = pEm->pSin_parts_ptr;

    pCur->pSuper = (u32 *)&pEm->M;
    pCur->pOya_parts = (u8 *)&pEm->Be_flg;
    *(u32 *)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = D_8009DB00;
    pEm->pSuper = (u32 *)&pEm->Super_matrix;

    while (n-- > 0) {
        *(u32 *)&pCur->Workm.m[0][0] = 0x1000;
        *(u32 *)&pCur->Workm.m[0][2] = 0;
        *(u32 *)&pCur->Workm.m[1][1] = 0x1000;
        *(u32 *)&pCur->Workm.m[2][0] = 0;
        *(u32 *)&pCur->Workm.m[2][2] = 0x1000;
        pCur->Workm.t[0] = 0;
        pCur->Workm.t[1] = 0;
        pCur->Workm.t[2] = 0;
        *(u32 *)&pCur->M[0][0] = 0x1000;
        *(u32 *)&pCur->M[0][2] = 0;
        *(u32 *)&pCur->M[1][1] = 0x1000;
        *(u32 *)&pCur->M[2][0] = 0;
        *(u32 *)&pCur->M[2][2] = 0x1000;
        pCur->Attribute = 0;
        pCur->Poly_rgb = 0x808080;
        *(u32 *)&pCur->Cdir_x = 0;
        pCur->Cdir_z = 0;
        pCur->Be_flg = 1;
        *(s16 *)&pCur->Workm.t[0] = 0;
        pCur->Free[0] = 0;
        pCur->Free[1] = 0;
        pCur->Free[2] = 0;
        pCur->Free[3] = 0;
        pCur->Free[4] = 0;
        pCur->Free[5] = 0;

        pCur->Pos_x = (s32)(s16)pPos[0];
        pCur->Old_x = (s16)pCur->Pos_x;
        pCur->Pos_y = (s32)(s16)pPos[1];
        pCur->Old_y = (s16)pCur->Pos_y;
        pCur->Pos_z = (s32)(s16)pPos[2];
        pCur->Old_z = (s16)pCur->Pos_z;
        pPos += 3;
        pCur++;
    }
}
