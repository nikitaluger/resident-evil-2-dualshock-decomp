/* identical to func_8002D244 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern GLOBAL_MIN gGpuWork;
#define G gGpuWork

#define OT_ADD(tmp, ot, z, bp, tag) { if (z >= 0x2000) { z = 8191; } tmp = ot + (((ULONG)z >> 3) & 0x3FF); z = *tmp; *tmp = (ULONG)bp & 0xFFFFFF; *(ULONG*)bp = (z & 0xFFFFFF) | tag; }
#define LOAD_SV3(d0, d1, d2, base, p, i) { d0 = base + p[(i)]; d1 = base + p[(i) + 2]; d2 = base + p[(i) + 4]; }

/* Sorts a TMD object's POLY_GT4 primitives into the ordering table: transforms vertices, backface-culls, projects, and OT-adds visible polys. */ VOID sortTmdPolyGt4(TMD_MEM* pTmd, POLY_GT4* bp, ULONG Cv, ULONG D0)
{
    SVECTOR* sp;
    SHORT* p_prim;
    ULONG* ot;
    ULONG* tmp;
    LONG D2;
    SVECTOR* s0;
    SVECTOR* s1;
    SVECTOR* s2;
    SVECTOR* s3;

    sp = (SVECTOR*)pTmd->ver_top;
    p_prim = (SHORT*)pTmd->prim_top;

    ot = G.Ot1[G.Cbuf_id];
    ((UCHAR*)&Cv)[3] = 0x3C | (D0 << 1);
    D0 = pTmd->n_poly;

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

Loop0:
    if (D0 == 0)
    {
        return;
    }

Loop1:
    gte_ldv3(s3, s1, s2);

    p_prim += 8;
    D0--;

    gte_rtpt_b();

    LOAD_SV3(s3, s1, s2, sp, p_prim, 1);

    gte_nclip_b();

    s0 = sp + p_prim[-1];

    gte_stopz(&D2);

    if (D2 < 0)
    {
        bp += 2;
        goto Loop0;
    }

    gte_stsxy3_gt4(bp);

    gte_ldv0(s0);
    gte_rtps();

    *(ULONG*)&bp->r0 = Cv;

    gte_avsz4_b();

    gte_stsxy(&bp->x3);
    gte_stotz(&D2);

    OT_ADD(tmp, ot, D2, bp, 0xC000000);

    bp += 2;
    if (D0)
    {
        goto Loop1;
    }
}
