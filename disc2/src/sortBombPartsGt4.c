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
    u8 pad00[0x70];
    u32 Poly_rgb;
    u8 pad74[0x24];
    s16 Free[10];
} PARTS_W;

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

extern u8 gDrawBufferId[];
extern s16 gBombRadiusTable[2][30];
#define Bomb_tbl gBombRadiusTable

/**
 * Sorts a GT4 TMD part with bomb/explosion displacement, offsetting each primitive outward along its
 * normal by a table-driven amount before transforming and inserting it into the ordering table.
 */
void sortBombPartsGt4(TMD_MEM *tmd, u8 *packet, PARTS_W *part) {
    POLY_GT4 *poly;
    SVECTOR *vertTop;
    SVECTOR *normTop;
    u32 *primIdx;
    u32 *otBase;
    u32 *otEntry;
    u32 polyCount;
    s32 otz;
    s32 bombScale;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;
    VECTOR *dispTrans;
    MATRIX savedMatrix;
    MATRIX dispMatrix;
    s32 bombFrame;
    u32 rgb;
    u32 bombType;

    poly = (POLY_GT4 *)packet;
    vertTop = (SVECTOR *)tmd->ver_top;
    normTop = (SVECTOR *)tmd->nor_top;
    primIdx = tmd->prim_top;
    polyCount = tmd->n_poly;
    otBase = (u32 *)((gDrawBufferId - 0x23B4) + ((s32)gDrawBufferId[0] << 12));
    bombFrame = (*(u16 *)&part->Free[4]) & 0x7FFF;
    bombType = (*(u16 *)&part->Free[4]) >> 15;

    gte_ReadRotMatrix_c(&savedMatrix);
    dispTrans = (VECTOR *)dispMatrix.t;

    s0 = normTop + (*primIdx & 0xFFFF);

    bombScale = Bomb_tbl[bombType][bombFrame];
    dispTrans->vx = (s0->vx >> 10) * bombScale;
    dispTrans->vy = (s0->vy >> 10) * bombScale;
    dispTrans->vz = (s0->vz >> 10) * bombScale;

    gte_ldlv0_load(dispTrans);

    rgb = part->Poly_rgb;
    rgb &= 0x00FFFFFF;
    rgb |= 0x3C000000;

    gte_rt_b();

    s3 = vertTop + (primIdx[0] >> 16);
    s1 = vertTop + (primIdx[1] >> 16);
    s2 = vertTop + (primIdx[2] >> 16);

    while (polyCount != 0) {
        gte_stlvnl((s32 *)dispTrans);
        gte_SetTransMatrix(&dispMatrix);
        gte_ldv3(s3, s1, s2);
        polyCount--;
        primIdx += 4;
        gte_rtpt_b();
        s3 = vertTop + (primIdx[0] >> 16);
        s1 = vertTop + (primIdx[1] >> 16);
        s2 = vertTop + (primIdx[2] >> 16);
        s0 = vertTop + (primIdx[-1] >> 16);
        gte_stsxy3_gt4(poly);
        gte_ldv0(s0);
        gte_rtps();
        *(u32 *)&poly->r0 = rgb;
        *(u32 *)&poly->r1 = rgb;
        *(u32 *)&poly->r2 = rgb;
        *(u32 *)&poly->r3 = rgb;
        gte_avsz4_b();
        gte_stsxy(&poly->xy3);
        gte_stotz(&otz);
        s0 = normTop + (*primIdx & 0xFFFF);
        gte_SetTransMatrix(&savedMatrix);
        bombScale = Bomb_tbl[bombType][bombFrame];
        dispTrans->vx = (s0->vx >> 10) * bombScale;
        dispTrans->vy = (s0->vy >> 10) * bombScale;
        dispTrans->vz = (s0->vz >> 10) * bombScale;
        gte_ldlv0_load(dispTrans);
        gte_rt();
        if (otz > 0x1FFF) {
            otz = 0x1FFF;
        }
        otEntry = otBase + (((u32)otz >> 3) & 0x3FF);
        otz = *otEntry;
        *otEntry = (u32)poly & 0x00FFFFFF;
        poly->tag = (otz & 0x00FFFFFF) | 0x0C000000;
        poly += 2;
    }
}
