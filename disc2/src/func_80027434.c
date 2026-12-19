typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 w[5];
} MAT_ROT_W;

typedef struct {
    u32 *ver_top;
    u32 n_ver;
    u32 *nor_top;
    u32 n_nor;
    u32 *prim_top;
    u32 n_poly;
} TMD_MEM;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    u8 padM[2];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad32[0x10];
    MATRIX Workm;
    u8 pad68[0x08];
    u32 Poly_rgb;
    u32 *pSuper;
    u8 pad78[0x14];
    s16 Size_x;
    s16 Size_y;
    s16 Size_z;
    u8 pad92[0x02];
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Be_flg;
    u8 pad04[0x34];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    u8 pad3E[0x15A];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    u32 xy0;
    u32 u0;
    u8 r1, g1, b1, cd1;
    u32 xy1;
    u32 u1;
    u8 r2, g2, b2, cd2;
    u32 xy2;
    u32 u2;
    u8 r3, g3, b3, cd3;
    u32 xy3;
    u32 u3;
} POLY_GT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    s16 x0, y0;
    u32 uv0;
    u8 r1, g1, b1, cd1;
    s16 x1, y1;
    u32 uv1;
    u8 r2, g2, b2, cd2;
    s16 x2, y2;
    u32 uv2;
} POLY_GT3;

extern u8 D_800CE598[];
extern u32 D_800CE2F0;
extern MATRIX D_800DCB60;
extern MATRIX D_8009DB20;

void func_80076F40(VECTOR *v);
void func_8008DBBC(MATRIX *m, VECTOR *v);
void func_8002CEB0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void func_8008D67C(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void func_8008DD1C(MATRIX *m);
u32 func_8002C83C(VECTOR *v, u32 cut);
void func_80028AD8(PARTS_W *pP_ptr, MATRIX *wm);
void func_80028DAC(PARTS_W *pP_ptr);
void func_80028EA4(PARTS_W *pP_ptr);
void func_8002940C(PARTS_W *pP_ptr, u32 a, u32 b);
void func_80027BEC(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void func_80027DBC(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);
void func_8002D3E4(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void func_8002D734(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr);
void func_8002DA9C(TMD_MEM *pT_head, POLY_GT3 *bp, PARTS_W *pP_ptr, u32 D0);
void func_8002DE0C(TMD_MEM *pT_head, POLY_GT4 *bp, PARTS_W *pP_ptr, u32 D0);

void func_80027434(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm) {
    MATRIX lm;
    MATRIX *pSuper;
    MATRIX *pM;
    VECTOR sv;
    VECTOR *v1;
    u32 Att;
    u32 Poly_rgb;
    u8 *c0;
    u8 *c1;
    u8 *c2;
    POLY_GT3 *pPacket;
    POLY_GT4 *pPacket2;
    TMD_MEM *tmd;
    TMD_MEM *tmd2;

    pSuper = (MATRIX *)pP_ptr->pSuper;
    pM = (MATRIX *)pP_ptr->M;

    if ((*pP_ptr->pOya_parts & 0x21) == 0x20) {
        pP_ptr->Be_flg = 0x20;
        return;
    }

    if ((be_flg & 0x40) == 0) {
        gte_SetRotMatrix(pSuper);
        gte_SetTransMatrix(pSuper);
        gte_ldclmv(pM);
        gte_rtir();
        c0 = (u8 *)pM + 2;
        c1 = (u8 *)wm + 2;
        gte_stclmv(wm);
        gte_ldclmv(c0);
        gte_rtir();
        c0 = (u8 *)pM + 4;
        c2 = (u8 *)wm + 4;
        gte_stclmv(c1);
        gte_ldclmv(c0);
        gte_rtir();
        v1 = (VECTOR *)&pP_ptr->Pos_x;
        gte_stclmv(c2);
        gte_ldlv0_c(v1);
        v1 = (VECTOR *)wm->t;
        gte_stlvnl((s32 *)v1);
    }

    if ((be_flg & 0x800) != 0) {
        *(s32 *)&lm.m[0][0] = *(s32 *)&pP_ptr->M[0][0];
        *(s32 *)&lm.m[0][2] = *(s32 *)&pP_ptr->M[0][2];
        *(s32 *)&lm.m[1][1] = *(s32 *)&pP_ptr->M[1][1];
        *(s32 *)&lm.m[2][0] = *(s32 *)&pP_ptr->M[2][0];
        *(s32 *)&lm.m[2][2] = *(s32 *)&pP_ptr->M[2][2];
        lm.t[0] = (pP_ptr->Pos_x * ((PARTS_W *)pP_ptr->pOya_parts)->Size_x) >> 12;
        lm.t[1] = (pP_ptr->Pos_y * ((PARTS_W *)pP_ptr->pOya_parts)->Size_y) >> 12;
        lm.t[2] = (pP_ptr->Pos_z * ((PARTS_W *)pP_ptr->pOya_parts)->Size_z) >> 12;
        func_8002CEB0(pSuper, &lm, wm);
    }

    if ((be_flg & 0x20) != 0) {
        func_80028AD8(pP_ptr, wm);
    }

    gte_SetRotMatrix(&D_8009DB20);
    gte_ldclmv(wm);
    gte_rtir();
    gte_stclmv(&lm);
    gte_ldclmv((u8 *)wm + 2);
    gte_rtir();
    gte_stclmv((u8 *)&lm + 2);
    gte_ldclmv((u8 *)wm + 4);
    gte_rtir();
    gte_stclmv((u8 *)&lm + 4);
    gte_SetLightMatrix_c(&lm);

    if ((be_flg & 0x1000) != 0) {
        func_80076F40((VECTOR *)wm->t);
        func_8008D67C(&D_8009DB20, wm, &lm);
        func_8008DD1C(&lm);
        func_80076F40((VECTOR *)pEm->pSin_parts_ptr->Workm.t);
    }

    gte_SetRotMatrix(&D_800DCB60);
    gte_SetTransMatrix(&D_800DCB60);
    gte_ldclmv(wm);
    gte_rtir();
    c0 = (u8 *)wm + 2;
    c1 = (u8 *)&lm + 2;
    tmd = (TMD_MEM *)pP_ptr->pTmd;
    gte_stclmv(&lm);
    gte_ldclmv(c0);
    gte_rtir();
    c0 = (u8 *)wm + 4;
    c2 = (u8 *)&lm + 4;
    tmd2 = (TMD_MEM *)pP_ptr->pTmd2;
    gte_stclmv(c1);
    gte_ldclmv(c0);
    gte_rtir();
    v1 = (VECTOR *)wm->t;
    Poly_rgb = pP_ptr->Poly_rgb;
    Att = pP_ptr->Attribute;
    gte_stclmv(c2);
    gte_ldlv0_c(v1);
    v1 = (VECTOR *)lm.t;
    pPacket = (POLY_GT3 *)pP_ptr->pPacket + D_800CE598[0];
    pPacket2 = (POLY_GT4 *)pP_ptr->pPacket2 + D_800CE598[0];
    gte_stlvnl((s32 *)v1);

    if ((be_flg & 0x400) != 0) {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        func_8008DBBC(&lm, &sv);
    }

    if ((be_flg & 0x2000) != 0) {
        sv.vx = pP_ptr->Size_x;
        sv.vy = pP_ptr->Size_y;
        sv.vz = pP_ptr->Size_z;
        ((MAT_ROT_W *)lm.m)->w[0] = 0x1000;
        ((MAT_ROT_W *)lm.m)->w[1] = 0;
        ((MAT_ROT_W *)lm.m)->w[2] = 0x1000;
        ((MAT_ROT_W *)lm.m)->w[3] = 0;
        ((MAT_ROT_W *)lm.m)->w[4] = 0x1000;
        func_8008DBBC(&lm, &sv);
        func_8008D67C(&lm, wm, &lm);
        *(VECTOR *)lm.t = *(VECTOR *)wm->t;
        func_8002CEB0(&D_800DCB60, &lm, &lm);
    }

    if ((be_flg & 0x8000) != 0) {
        if (func_8002C83C((VECTOR *)pP_ptr->Workm.t, D_800CE2F0) == 0) {
            be_flg |= 0x4000;
        }
    }

    gte_SetRotMatrix(&lm);
    gte_SetTransMatrix(&lm);

    if ((be_flg & 0x4000) == 0) {
        if ((be_flg & 0x18) == 0) {
            func_80027BEC(tmd, pPacket, Poly_rgb, (Att & 2) >> 1);
            func_80027DBC(tmd2, pPacket2, Poly_rgb, (Att & 2) >> 1);
            if ((be_flg & 0x80) != 0) {
                func_8002940C((PARTS_W *)&pP_ptr->Attribute, *(u32 *)pP_ptr->Free, *(u32 *)&pP_ptr->Free[2]);
            }
            return;
        }
        if ((be_flg & 8) != 0) {
            func_8002D3E4(tmd, (u8 *)pPacket, pP_ptr);
            func_8002D734(tmd2, (u8 *)pPacket2, pP_ptr);
        }
        if ((be_flg & 0x10) != 0) {
            func_8002DA9C(tmd, pPacket, pP_ptr, (Att & 2) >> 1);
            func_8002DE0C(tmd2, pPacket2, pP_ptr, (Att & 2) >> 1);
        }
    }

    if ((be_flg & 8) != 0) {
        func_80028DAC(pP_ptr);
    } else if ((be_flg & 0x10) != 0) {
        func_80028EA4(pP_ptr);
    }
}








