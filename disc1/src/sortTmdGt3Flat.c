typedef struct {
    s16 x, y, z, pad;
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
    u16 x, y;
    u8 r0, g0, b0, code;
} POLY_GT3;

extern u8 gCbufId[];

/**
 * Transforms and sorts one flat-shaded, unlit Gouraud triangle list of a TMD
 * mesh: each polygon's three vertices go through RTPS + normal clip, and if the
 * triangle is visible and inside the depth range its projected screen
 * coordinates and the shared colour are written into the primitive, which is
 * then linked into the current draw buffer's ordering table.
 */
void sortTmdGt3Flat(TmdMesh *mesh, u8 *prim, s32 rgb, s32 code) {
    SVECTOR *verts;
    s16 *indices;
    u8 *otBase;
    u8 *otEntry;
    SVECTOR *v1;
    SVECTOR *v2;
    SVECTOR *v0;
    s32 temp;

    verts = mesh->ver_top;
    indices = mesh->prim_top;
    otBase = (u8 *)gCbufId - 0x23B4 + gCbufId[0] * 0x1000;
    *(u8 *)((u8 *)&rgb + 3) = 0x34 | (code << 1);
    code = mesh->n_poly;    /* the code is dead now; the argument is reused as the polygon count */

    v0 = verts + indices[1];
    v1 = verts + indices[3];
    v2 = verts + indices[5];

Loop0:
    if (code == 0) {
        return;
    }
Loop1:
    gte_ldv3(v0, v1, v2);
    indices += 6;
    code--;
    gte_rtpt_b();
    v1 = verts + indices[3];
    v2 = verts + indices[5];
    gte_nclip_b();
    v0 = verts + indices[1];
    gte_stflg_m(&temp);
    if (temp < 0) {
        prim += 0x50;
        goto Loop0;
    }
    gte_avsz3_b();
    *(u32 *)(prim + 4) = rgb;
    gte_stsxy3_gt3(prim);
    gte_stotz_m(&temp);
    if (temp >= 0x2000) {
        temp = 8191;
    }
    otEntry = otBase + ((((u32)temp >> 3) & 0x3FF) << 2);
    temp = *(s32 *)otEntry;
    *(u32 *)otEntry = (u32)prim & 0xFFFFFF;
    *(u32 *)prim = (temp & 0xFFFFFF) | 0x9000000;
    prim += 0x50;
    if (code != 0) {
        goto Loop1;
    }
}
