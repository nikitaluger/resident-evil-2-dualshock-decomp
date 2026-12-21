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
} POLY_GT3;

extern u8 gDrawBufferId[];

/**
 * Draws all polygons of a TMD model as Gouraud-shaded textured triangles.
 * For each polygon it transforms the three vertices with the GTE, culls back
 * faces and polygons outside the depth range, writes the projected coordinates
 * and colours into the primitive, and links the primitive into the ordering
 * table at its averaged depth.  `color` is the primitive colour word and `semi`
 * the colour-code bits shifted into the polygon code.
 */
void drawTmdPolygons(TMD_MEM *tmd, POLY_GT3 *poly, u32 color, u32 semi) {
    SVECTOR *verTop;
    SVECTOR *norTop;
    s16 *prim;
    u32 polyCount;
    u32 otz;
    u32 *otBase;
    u32 *otEntry;
    SVECTOR *vec0;
    SVECTOR *vec1;
    SVECTOR *vec2;
    SVECTOR *vec3;

    verTop = (SVECTOR *)tmd->ver_top;
    prim = tmd->prim_top;
    otBase = (u32 *)((gDrawBufferId - 0x23B4) + ((s32)gDrawBufferId[0] << 12));
    ((u8 *)&color)[3] = 0x34 | (semi << 1);
    polyCount = tmd->n_poly;
    gte_ldrgb(&color);
    vec3 = verTop + prim[1];
    vec1 = verTop + prim[3];
    vec2 = verTop + prim[5];
Loop0:
    if (polyCount == 0) {
        return;
    }
Loop1:
    gte_ldv3(vec3, vec1, vec2);
    prim += 6;
    polyCount--;
    gte_rtpt_b();
    norTop = tmd->nor_top;
    vec0 = norTop + prim[-6];
    vec1 = norTop + prim[-4];
    vec2 = norTop + prim[-2];
    gte_nclip_b();
    vec3 = verTop + prim[1];
    gte_stopz((s32 *)&otz);
    if ((s32)otz < 1) {
        poly += 2;
        vec1 = verTop + prim[3];
        vec2 = verTop + prim[5];
        goto Loop0;
    }
    gte_avsz3_b();
    gte_stsxy3_gt3(&poly->tag);
    gte_stotz((s32 *)&otz);
    gte_ldv3(vec0, vec1, vec2);
    gte_ncct();
    vec1 = verTop + prim[3];
    vec2 = verTop + prim[5];
    if ((s32)otz < 8) {
        poly += 2;
        goto Loop0;
    }
    if ((s32)otz >= 0x2000) {
        otz = 0x1FFF;
    }
    otEntry = otBase + ((otz >> 3) & 0x3FF);
    otz = *otEntry;
    *otEntry = (u32)poly & 0xFFFFFF;
    poly->tag = (otz & 0xFFFFFF) | 0x9000000;
    poly += 2;
    gte_strgb3_gt3(poly - 2);
    if (polyCount != 0) {
        goto Loop1;
    }
}
