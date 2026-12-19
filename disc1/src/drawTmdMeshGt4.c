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

extern u8 gCbufId[];

/**
 * Transforms, lights and depth-sorts the polygons of a TMD mesh, emitting 4-vertex gouraud-shaded
 * GT4 primitives into the ordering table. Vertices go through the GTE (RTPT/NCCS/NCCT/AVSZ4);
 * back-facing or off-screen polygons are skipped and each kept primitive is linked into its depth
 * bucket.
 */
void drawTmdMeshGt4(TMD_MEM *pTmd, POLY_GT4 *pPrim, u32 rgb, u32 code) {
    u32 nPoly;
    SVECTOR *pVert;
    s16 *pPrimIdx;
    u32 *pOTBase;
    u32 *pOTEntry;
    s32 otz;
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    SVECTOR *v3;

    pVert = (SVECTOR *)pTmd->ver_top;
    pPrimIdx = pTmd->prim_top;
    pOTBase = (u32 *)((gCbufId - 0x23B4) + ((s32)gCbufId[0] << 12));
    ((u8 *)&rgb)[3] = (u8)((code << 1) | 0x3C);
    nPoly = pTmd->n_poly;
    v3 = pVert + pPrimIdx[1];
    v1 = pVert + pPrimIdx[3];
    v2 = pVert + pPrimIdx[5];
    gte_ldrgb(&rgb);
Loop0:
    if (nPoly == 0) {
        return;
    }
Loop1:
    gte_ldv3(v3, v1, v2);
    pPrimIdx += 8;
    nPoly--;
    gte_rtpt_b();
    v3 = pVert + pPrimIdx[1];
    gte_nclip_b();
    v0 = pVert + pPrimIdx[-1];
    gte_stopz(&otz);
    if (otz < 0) {
        pPrim += 2;
        v1 = pVert + pPrimIdx[3];
        v2 = pVert + pPrimIdx[5];
        goto Loop0;
    }
    gte_stsxy3_gt4(pPrim);
    gte_ldv0(v0);
    gte_rtps();
    v0 = (SVECTOR *)pTmd->nor_top + pPrimIdx[-2];
    gte_ldv0(v0);
    gte_nccs();
    v0 = (SVECTOR *)pTmd->nor_top + pPrimIdx[-8];
    v1 = (SVECTOR *)pTmd->nor_top + pPrimIdx[-6];
    v2 = (SVECTOR *)pTmd->nor_top + pPrimIdx[-4];
    gte_avsz4_b();
    gte_stsxy(&pPrim->x3);
    gte_strgb(&pPrim->r3);
    gte_stotz(&otz);
    gte_ldv3(v0, v1, v2);
    gte_ncct();
    v1 = pVert + pPrimIdx[3];
    v2 = pVert + pPrimIdx[5];
    if (otz < 8) {
        pPrim += 2;
        goto Loop0;
    }
    if (otz >= 0x2000) {
        otz = 0x1FFF;
    }
    pOTEntry = pOTBase + (((u32)otz >> 3) & 0x3FF);
    otz = *pOTEntry;
    *pOTEntry = (u32)pPrim & 0xFFFFFF;
    pPrim->tag = (otz & 0xFFFFFF) | 0xC000000;
    pPrim += 2;
    gte_strgb3_gt3(pPrim - 2);
    if (nPoly) {
        goto Loop1;
    }
}
