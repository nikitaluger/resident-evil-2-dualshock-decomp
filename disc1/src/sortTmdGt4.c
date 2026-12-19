#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned long ULONG;
typedef short SHORT;
typedef int LONG;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    UCHAR tag[4];
    UCHAR r0, g0, b0, code;
    s16 x0, y0;
    UCHAR pad0[8];
    s16 x1, y1;
    UCHAR pad1[8];
    s16 x2, y2;
    UCHAR pad2[8];
    s16 x3, y3;
    UCHAR pad3[4];
} POLY_GT4;

typedef struct TMD_MEM {
    ULONG* ver_top;
    ULONG n_ver;
    ULONG* nor_top;
    ULONG n_nor;
    ULONG* prim_top;
    ULONG n_poly;
    ULONG scale;
} TMD_MEM;

typedef struct {
    UCHAR pad0[0x44];
    ULONG Ot1[2][1024];
    UCHAR pad1[0x23F8 - 0x2044];
    UCHAR Cbuf_id;
} GLOBAL_MIN;

extern GLOBAL_MIN gGame;
#define G gGame

#define OT_ADD(tmp, ot, z, bp, tag) { if (z >= 0x2000) { z = 8191; } tmp = ot + (((ULONG)z >> 3) & 0x3FF); z = *tmp; *tmp = (ULONG)bp & 0xFFFFFF; *(ULONG*)bp = (z & 0xFFFFFF) | tag; }
#define LOAD_SV3(d0, d1, d2, base, p, i) { d0 = base + p[(i)]; d1 = base + p[(i) + 2]; d2 = base + p[(i) + 4]; }

/**
 * Projects and sorts a TMD model's GT4 (quad Gouraud/textured) polygons:
 * loads the model's vertex and primitive-index arrays, walks the polygon
 * list, transforms each quad through the GTE, drops quads behind the
 * camera, and links the rest into the ordering-table bucket for their depth.
 */
VOID sortTmdGt4(TMD_MEM* tmd, POLY_GT4* prim, ULONG colorCode, ULONG count)
{
    SVECTOR* verts;
    SHORT* primIdx;
    ULONG* ot;
    ULONG* otEntry;
    LONG otz;
    SVECTOR* vec0;
    SVECTOR* vec1;
    SVECTOR* vec2;
    SVECTOR* vec3;

    verts = (SVECTOR*)tmd->ver_top;
    primIdx = (SHORT*)tmd->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    ((UCHAR*)&colorCode)[3] = 0x3C | (count << 1);
    count = tmd->n_poly;

    LOAD_SV3(vec3, vec1, vec2, verts, primIdx, 1);

Loop0:
    if (count == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(vec3, vec1, vec2);

    primIdx += 8;
    count--;

    gte_rtpt_b();

    LOAD_SV3(vec3, vec1, vec2, verts, primIdx, 1);

    gte_nclip_b();

    vec0 = verts + primIdx[-1];

    gte_stopz(&otz);

    if (otz < 0)
    {
        prim += 2;
        goto Loop0;
    }

    gte_stsxy3_gt4(prim);

    gte_ldv0(vec0);
    gte_rtps();

    *(ULONG*)&prim->r0 = colorCode;

    gte_avsz4_b();

    gte_stsxy(&prim->x3);
    gte_stotz(&otz);

    OT_ADD(otEntry, ot, otz, prim, 0xC000000);

    prim += 2;
    if (count)
    {
        goto Loop1;
    }
}
