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
    s16 x0, y0;
    u32 uv0;
    u8 r1, g1, b1, cd1;
    s16 x1, y1;
    u32 uv1;
    u8 r2, g2, b2, cd2;
    s16 x2, y2;
    u32 uv2;
} POLY_GT3;

extern u8 gCbufId[];
extern s16 gBombDisplaceTable[2][30];
#define Bomb_tbl gBombDisplaceTable

/**
 * Sorts and clips a batch of bomb-part GT3 triangles: transforms each primitive with the GTE, scales
 * its vertices by the per-type bomb radius, and links the finished polygon into the ordering table by
 * depth.
 */
void sortBombPartsGt3(TMD_MEM *pT_head, u8 *pPacket, PARTS_W *pP_ptr) {
    POLY_GT3 *bp;
    SVECTOR *sp;
    SVECTOR *np;
    u32 *p_prim;
    u32 *ot;
    u32 *tmp;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;
    VECTOR *v;
    u32 cnt0;
    s32 otz;
    s32 scale;
    MATRIX bbm1;
    MATRIX bbm0;
    u32 tb_info;
    u32 Tb_cnt;
    u32 rgb;
    u32 Tb_no;

    bp = (POLY_GT3 *)pPacket;
    sp = (SVECTOR *)pT_head->ver_top;
    np = (SVECTOR *)pT_head->nor_top;
    p_prim = pT_head->prim_top;
    cnt0 = pT_head->n_poly;
    ot = (u32 *)((gCbufId - 0x23B4) + ((s32)gCbufId[0] << 12));

    tb_info = *(u16 *)&pP_ptr->Free[4];
    Tb_cnt = tb_info & 0x7FFF;
    Tb_no = tb_info >> 15;

    s0 = &np[*p_prim & 0xFFFF];

    gte_ReadRotMatrix_c(&bbm0);

    v = (VECTOR *)bbm1.t;

    otz = Bomb_tbl[Tb_no][Tb_cnt];
    v->vx = (s0->vx >> 10) * otz;
    v->vy = (s0->vy >> 10) * otz;
    v->vz = (s0->vz >> 10) * otz;

    gte_ldlv0_load(v);

    rgb = pP_ptr->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;

    gte_rt_b();

    s3 = &sp[p_prim[0] >> 16];
    s1 = &sp[p_prim[1] >> 16];
    s2 = &sp[p_prim[2] >> 16];

    while (cnt0 != 0) {
        gte_stlvnl((s32 *)v);

        gte_SetTransMatrix(&bbm1);

        gte_ldv3(s3, s1, s2);

        p_prim += 3;
        cnt0--;

        gte_rtpt_b();

        s3 = &sp[p_prim[0] >> 16];
        s1 = &sp[p_prim[1] >> 16];
        s2 = &sp[p_prim[2] >> 16];

        s0 = &np[*p_prim & 0xFFFF];

        gte_avsz3_b();

        *(u32 *)&bp->r0 = rgb;
        *(u32 *)&bp->r1 = rgb;
        *(u32 *)&bp->r2 = rgb;

        gte_stsxy3_gt3(&bp->tag);
        gte_stotz(&otz);

        gte_SetTransMatrix(&bbm0);

        scale = Bomb_tbl[Tb_no][Tb_cnt];
        v->vx = (s0->vx >> 10) * scale;
        v->vy = (s0->vy >> 10) * scale;
        v->vz = (s0->vz >> 10) * scale;

        gte_ldlv0_load(v);
        gte_rt();

        if (otz > 0x1FFF) {
            otz = 0x1FFF;
        }

        tmp = ot + (((u32)otz >> 3) & 0x3FF);
        otz = *tmp;
        *tmp = (u32)bp & 0x00FFFFFF;
        bp->tag = (otz & 0x00FFFFFF) | 0x09000000;
        bp += 2;
    }
}
