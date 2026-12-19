/* identical to sortAidaJointParts in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u8 pad18[0x30];
    MATRIX Workm;
    u8 pad68[0x08];
    u32 Poly_rgb;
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
extern MATRIX D_8009DB00;
extern MATRIX D_8009DB20;
extern MATRIX D_8009DB40;

void func_80076F40(VECTOR *v);
void func_8008DD4C(MATRIX *m);
void func_8002CEB0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
u32 func_8002C83C(VECTOR *v, u32 cut);
void func_80027BEC(TMD_MEM *pT_head, POLY_GT3 *bp, u32 rgb, u32 Att);
void func_80027DBC(TMD_MEM *pT_head, POLY_GT4 *bp, u32 rgb, u32 Att);

void func_80019B3C(ENEMY_WORK *pEm) {
    POLY_GT4 *p4;
    u32 Hit_flg;
    MATRIX *r0;
    PARTS_W *pP_ptr;
    MATRIX *m2;
    u32 *tmd2;
    TMD_MEM *pT_head;
    u32 rgb;
    u32 Att;
    MATRIX M;
    MATRIX M1;

    pP_ptr = pEm->pSin_parts_ptr;
    func_80076F40((VECTOR *)pP_ptr->Workm.t);
    func_8008DD4C(&D_8009DB40);
    func_8002CEB0(&D_800DCB60, &D_8009DB00, &M);
    m2 = &M1;
    func_8002CEB0(&D_8009DB20, &D_8009DB00, m2);
    Hit_flg = func_8002C83C((VECTOR *)&pEm->Pos_x, D_800CE2F0);

    if ((Hit_flg != 0) && (pEm->Be_flg & 0x80000) == 0) {
        gte_SetRotMatrix(&M);
        gte_SetTransMatrix(&M);
        gte_SetLightMatrix_c(m2);

        pP_ptr = pEm->pSin_parts_ptr;
        rgb = pP_ptr->Poly_rgb;
        Att = (pP_ptr->Attribute & 2) >> 1;
        tmd2 = pP_ptr->pPacket2;
        pT_head = (TMD_MEM *)pP_ptr->pTmd2;
        p4 = (POLY_GT4 *)(tmd2 + (u32)D_800CE598[0] * 0xD);

        func_80027BEC((TMD_MEM *)pP_ptr->pTmd,
                      (POLY_GT3 *)(pP_ptr->pPacket + (u32)D_800CE598[0] * 10),
                      rgb, Att);
        func_80027DBC(pT_head, p4, rgb, Att);
    }
}
