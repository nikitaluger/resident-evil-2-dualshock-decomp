typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    SVECTOR *ver_top;
    u32 n_ver;
    SVECTOR *nor_top;
    u32 n_nor;
    s16 *prim_top;
    u32 n_poly;
} TMD_MEM;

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
    u8 r3, g3, b3, cd3;
    s16 x3, y3;
    u32 uv3;
} POLY_GT4;

extern u8 gDrawBufferId[];

/**
 * Projects one GT4 polygon batch from a TMD through the GTE and links the visible
 * primitives into the ordering table.  For each primitive it loads three vertices,
 * runs RTPT, culls on the projected Z, writes the screen XY and RGB into the packet,
 * computes the average Z with AVSZ4 and inserts the packet at the matching
 * ordering-table depth; the loop ends when the primitive count runs out.
 */
void sortTmdGt4Prims(TMD_MEM *pTmd, POLY_GT4 *pGt4, u32 rgb, u32 semiTrans) {
    u32 nPoly;
    SVECTOR *verts;
    s16 *prims;
    u32 *otBase;
    u32 *pOtEntry;
    s32 otz;
    SVECTOR *p0;
    SVECTOR *p1;
    SVECTOR *p2;
    SVECTOR *p3;

    verts = (SVECTOR *)pTmd->ver_top;
    prims = pTmd->prim_top;
    otBase = (u32 *)((gDrawBufferId - 0x23B4) + ((s32)gDrawBufferId[0] << 12));
    ((u8 *)&rgb)[3] = (u8)((semiTrans << 1) | 0x3C);
    nPoly = pTmd->n_poly;
    p3 = verts + prims[1];
    p1 = verts + prims[3];
    p2 = verts + prims[5];
    gte_ldrgb(&rgb);
Loop0:
    if (nPoly == 0) {
        return;
    }
Loop1:
    gte_ldv3(p3, p1, p2);
    prims += 8;
    nPoly--;
    gte_rtpt_b();
    p3 = verts + prims[1];
    gte_nclip_b();
    p0 = verts + prims[-1];
    gte_stopz(&otz);
    if (otz < 0) {
        pGt4 += 2;
        p1 = verts + prims[3];
        p2 = verts + prims[5];
        goto Loop0;
    }
    gte_stsxy3_gt4(pGt4);
    gte_ldv0(p0);
    gte_rtps();
    p0 = (SVECTOR *)pTmd->nor_top + prims[-2];
    gte_ldv0(p0);
    gte_nccs();
    p0 = (SVECTOR *)pTmd->nor_top + prims[-8];
    p1 = (SVECTOR *)pTmd->nor_top + prims[-6];
    p2 = (SVECTOR *)pTmd->nor_top + prims[-4];
    gte_avsz4_b();
    gte_stsxy(&pGt4->x3);
    gte_strgb(&pGt4->r3);
    gte_stotz(&otz);
    gte_ldv3(p0, p1, p2);
    gte_ncct();
    p1 = verts + prims[3];
    p2 = verts + prims[5];
    if (otz < 8) {
        pGt4 += 2;
        goto Loop0;
    }
    if (otz >= 0x2000) {
        otz = 0x1FFF;
    }
    pOtEntry = otBase + (((u32)otz >> 3) & 0x3FF);
    otz = *pOtEntry;
    *pOtEntry = (u32)pGt4 & 0xFFFFFF;
    pGt4->tag = (otz & 0xFFFFFF) | 0xC000000;
    pGt4 += 2;
    gte_strgb3_gt3(pGt4 - 2);
    if (nPoly) {
        goto Loop1;
    }
}
