/* identical to func_800498F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    s16 x0, y0;
    u32 u0;
    u8 r1, g1, b1, cd1;
    s16 x1, y1;
    u32 u1;
    u8 r2, g2, b2, cd2;
    s16 x2, y2;
    u32 u2;
    u8 r3, g3, b3, cd3;
    s16 x3, y3;
    u32 u3;
} POLY_GT4;

typedef struct {
    SVECTOR *pSv4;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    s8 Be_flg;
    s8 reserved0b;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    s8 reserved12;
    s8 reserved13;
    u32 Rgb;
    POLY_GT4 Prim[2];
} POLY_EFF;

typedef struct {
    u8 pad0[4];
    u32 Ot1[2][0x400];
    u8 pad1[0x23B8 - 4 - 0x2000];
    u8 Cbuf_id;
} GSt;

extern GSt D_800CC1E0;
extern POLY_EFF D_800DBB50[1];
extern MATRIX D_800DCB60;
extern s32 D_800CFBE8;
extern s32 D_800CFBEC;
extern s32 D_800CFBF0;

void func_8008E1AC(void *a, void *b);
void func_8002CEB0(void *a, void *b, void *c);
void func_8008DCEC(void *a);
void func_8008DD7C(void *a);

void func_800498CC(void) {
    POLY_EFF *pPe;
    POLY_GT4 *pGt4;
    u32 otz;
    u32 *ot;
    u32 *q;
    u32 oldtag;
    MATRIX Tm;
    MATRIX Tm1;

    pPe = &D_800DBB50[0];
    pGt4 = &pPe->Prim[D_800CC1E0.Cbuf_id];
    ot = D_800CC1E0.Ot1[D_800CC1E0.Cbuf_id];

    func_8008E1AC((void *)&pPe->Cdir_x, (void *)&Tm);
    Tm.t[0] = D_800CFBE8 + 1000;
    Tm.t[1] = D_800CFBEC - 1000;
    Tm.t[2] = D_800CFBF0;
    func_8002CEB0((void *)&D_800DCB60, (void *)&Tm, (void *)&Tm1);
    func_8008DCEC((void *)&Tm1);
    func_8008DD7C((void *)&Tm1);

    gte_ldv3c((void *)pPe->pSv4);
    gte_rtpt();
    gte_stsxy3_gt3(pGt4);

    gte_ldv0(&pPe->pSv4[3]);
    gte_rtps();
    gte_stsxy(&pGt4->x3);

    gte_avsz4();
    gte_stotz(&otz);
    if (otz > 0x1FFF) {
        otz = 0x1FFF;
    }

    oldtag = pGt4->tag;
    q = (u32 *)(((u32)(otz >> 3) << 2) + (u32)ot);
    oldtag = (oldtag & 0xFF000000) | (*q & 0xFFFFFF);
    pGt4->tag = oldtag;
    *q = (*q & 0xFF000000) | ((u32)pGt4 & 0xFFFFFF);
}
