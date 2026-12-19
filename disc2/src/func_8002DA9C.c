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
    u8 pad00[0x60];
    s32 Workm_t1;
    u8 pad64[0x0C];
    u32 Poly_rgb;
    u8 pad74[0x24];
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad00[0x1C2];
    s16 Ground;
} ENEMY_WORK;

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
extern ENEMY_WORK *D_800CE2E8;
extern MATRIX D_800DCB60;

/**
 * Sorts a GT3 TMD part with a ground-clamped shadow projection. Transforms and lights the part's GT3
 * primitives into the ordering table, and when a primitive faces away from the camera it projects its
 * first vertex toward the ground plane.
 */
void func_8002DA9C(TMD_MEM *pT_head, POLY_GT3 *bp, PARTS_W *pP_ptr, u32 D0) {
    SVECTOR *vertTop;
    s16 *prim;
    u32 *otBase;
    u32 *otEntry;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;
    s32 otz;
    s32 nclip;
    u32 rgb;
    VECTOR trans;
    VECTOR *projTrans;
    MATRIX savedMatrix;
    MATRIX projMatrix;
    s32 partWorldY;
    s32 offsetY;
    s32 groundY;

    groundY = D_800CE2E8->Ground;

    trans.vx = 0;
    offsetY = pP_ptr->Free[0];
    trans.vy = offsetY;
    trans.vz = 0;
    gte_ReadRotMatrix_c(&savedMatrix);
    projTrans = (VECTOR *)projMatrix.t;

    partWorldY = pP_ptr->Workm_t1;

    vertTop = (SVECTOR *)pT_head->ver_top;
    prim = (s16 *)pT_head->prim_top;

    otBase = (u32 *)((D_800CE598 - 0x23B4) + ((s32)D_800CE598[0] << 12));

    D0 = pT_head->n_poly;

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;

    gte_ldrgb(&rgb);

    s3 = vertTop + prim[1];
    s1 = vertTop + prim[3];
    s2 = vertTop + prim[5];

Loop0:
    if (D0 == 0) {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    prim += 6;
    D0--;

    gte_rtpt_b();

    s0 = (SVECTOR *)pT_head->nor_top + prim[-6];
    s1 = (SVECTOR *)pT_head->nor_top + prim[-4];
    s2 = (SVECTOR *)pT_head->nor_top + prim[-2];

    gte_nclip_b();

    gte_stopz(&nclip);

    gte_avsz3();
    gte_stsxy3_gt3(bp);
    gte_stotz(&otz);

    gte_ldv3(s0, s1, s2);
    gte_ncct();

    s1 = vertTop + prim[3];
    s2 = vertTop + prim[5];

    if (otz >= 0x2000) {
        otz = 0x1FFF;
    }

    otEntry = otBase + (((u32)otz >> 3) & 0x3FF);
    otz = *otEntry;
    *otEntry = (u32)bp & 0xFFFFFF;
    *(u32 *)bp = (otz & 0xFFFFFF) | 0x9000000;
    bp += 2;

    gte_strgb3_gt3(bp - 2);

    if (nclip < 0) {
        s3 = vertTop + prim[1];
        goto Loop0;
    }

    trans.vy = offsetY;
    if (groundY < partWorldY + s3->vy + offsetY) {
        trans.vy = -partWorldY - s3->vy + groundY;
    }

    gte_SetRotMatrix(&D_800DCB60);
    gte_ldlv0_c(&trans);
    gte_stlvnl((s32 *)projTrans);
    gte_SetTransMatrix(&projMatrix);
    gte_ldv0(s3);
    gte_rtps();
    s3 = vertTop + prim[1];
    gte_stsxy(&(bp - 2)->x0);
    gte_SetRotMatrix(&savedMatrix);
    gte_SetTransMatrix(&savedMatrix);

    if (D0) {
        goto Loop1;
    }
}
