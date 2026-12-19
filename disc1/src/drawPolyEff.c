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
    SVECTOR *pVerts;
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
    u32 Ot[2][0x400];
    u8 pad1[0x23B8 - 4 - 0x2000];
    u8 Cbuf_id;
} OT_WORK;

extern OT_WORK gOtWork;
extern POLY_EFF gPolyEff[1];
extern MATRIX GsWSMATRIX;
extern s32 Player_Pos_x;
extern s32 Player_Pos_y;
extern s32 Player_Pos_z;

void RotMatrix(void *a, void *b);
void CompM(void *a, void *b, void *c);
void SetRotMatrix(void *a);
void SetTransMatrix(void *a);

/**
 * Draws one polygon-effect quad: builds a matrix at the player position from
 * the effect's direction, composes it with the world-screen matrix, transforms
 * the four vertices with the GTE and links the resulting GT4 primitive into
 * the ordering-table bucket for its depth.
 */
void drawPolyEff(void) {
    POLY_EFF *pEff;
    POLY_GT4 *pPrim;
    u32 otz;
    u32 *pOt;
    u32 *pSlot;
    u32 tag;
    MATRIX mLocal;
    MATRIX mWorld;

    pEff = &gPolyEff[0];
    pPrim = &pEff->Prim[gOtWork.Cbuf_id];
    pOt = gOtWork.Ot[gOtWork.Cbuf_id];

    RotMatrix((void *)&pEff->Cdir_x, (void *)&mLocal);
    mLocal.t[0] = Player_Pos_x + 1000;
    mLocal.t[1] = Player_Pos_y - 1000;
    mLocal.t[2] = Player_Pos_z;
    CompM((void *)&GsWSMATRIX, (void *)&mLocal, (void *)&mWorld);
    SetRotMatrix((void *)&mWorld);
    SetTransMatrix((void *)&mWorld);

    gte_ldv3c((void *)pEff->pVerts);
    gte_rtpt();
    gte_stsxy3_gt3(pPrim);

    gte_ldv0(&pEff->pVerts[3]);
    gte_rtps();
    gte_stsxy(&pPrim->x3);

    gte_avsz4();
    gte_stotz(&otz);
    if (otz > 0x1FFF) {
        otz = 0x1FFF;
    }

    /* addPrim: link the primitive into its ordering-table bucket */
    tag = pPrim->tag;
    pSlot = (u32 *)(((u32)(otz >> 3) << 2) + (u32)pOt);
    tag = (tag & 0xFF000000) | (*pSlot & 0xFFFFFF);
    pPrim->tag = tag;
    *pSlot = (*pSlot & 0xFF000000) | ((u32)pPrim & 0xFFFFFF);
}
