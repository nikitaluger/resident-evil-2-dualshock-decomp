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
} TmdMesh;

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

/**
 * Transforms and sorts one flat-shaded, Gouraud-coloured triangle (POLY_GT3)
 * list of a TMD mesh. Each polygon's three vertices go through the GTE
 * (RTPS + normal clip), and if it is visible and within the depth range the
 * projected screen coordinates and colours are written into the primitive and
 * the primitive is linked into the ordering table for the current draw buffer.
 */
void sortTmdGt3(TmdMesh *mesh, POLY_GT3 *prim, u32 rgb, u32 code) {
    SVECTOR *verts;
    SVECTOR *normals;
    s16 *indices;
    u32 polyCount;
    u32 z;
    u32 *otBase;
    u32 *otEntry;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;

    verts = (SVECTOR *)mesh->ver_top;
    indices = mesh->prim_top;
    otBase = (u32 *)((gCbufId - 0x23B4) + ((s32)gCbufId[0] << 12));
    ((u8 *)&rgb)[3] = 0x34 | (code << 1);
    polyCount = mesh->n_poly;
    gte_ldrgb(&rgb);
    s3 = verts + indices[1];
    s1 = verts + indices[3];
    s2 = verts + indices[5];
Loop0:
    if (polyCount == 0) {
        return;
    }
Loop1:
    gte_ldv3(s3, s1, s2);
    indices += 6;
    polyCount--;
    gte_rtpt_b();
    normals = mesh->nor_top;
    s0 = normals + indices[-6];
    s1 = normals + indices[-4];
    s2 = normals + indices[-2];
    gte_nclip_b();
    s3 = verts + indices[1];
    gte_stopz((s32 *)&z);
    if ((s32)z < 1) {
        prim += 2;
        s1 = verts + indices[3];
        s2 = verts + indices[5];
        goto Loop0;
    }
    gte_avsz3_b();
    gte_stsxy3_gt3(&prim->tag);
    gte_stotz((s32 *)&z);
    gte_ldv3(s0, s1, s2);
    gte_ncct();
    s1 = verts + indices[3];
    s2 = verts + indices[5];
    if ((s32)z < 8) {
        prim += 2;
        goto Loop0;
    }
    if ((s32)z >= 0x2000) {
        z = 0x1FFF;
    }
    otEntry = otBase + ((z >> 3) & 0x3FF);
    z = *otEntry;
    *otEntry = (u32)prim & 0xFFFFFF;
    prim->tag = (z & 0xFFFFFF) | 0x9000000;
    prim += 2;
    gte_strgb3_gt3(prim - 2);
    if (polyCount != 0) {
        goto Loop1;
    }
}
