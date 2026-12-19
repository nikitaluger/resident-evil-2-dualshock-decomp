/* identical to func_80027DBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern u8 D_800CE598[];

void func_80027DBC(TMD_MEM *pT_head, POLY_GT4 *bp, u32 Cv, u32 D0) {
    u32 n_poly;
    SVECTOR *ver_p;
    s16 *prim_p;
    u32 *ot;
    u32 *pOT;
    s32 sp;
    SVECTOR *s0;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;

    ver_p = (SVECTOR *)pT_head->ver_top;
    prim_p = pT_head->prim_top;
    ot = (u32 *)((D_800CE598 - 0x23B4) + ((s32)D_800CE598[0] << 12));
    ((u8 *)&Cv)[3] = (u8)((D0 << 1) | 0x3C);
    n_poly = pT_head->n_poly;
    s3 = ver_p + prim_p[1];
    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];
    gte_ldrgb(&Cv);
Loop0:
    if (n_poly == 0) {
        return;
    }
Loop1:
    gte_ldv3(s3, s1, s2);
    prim_p += 8;
    n_poly--;
    gte_rtpt_b();
    s3 = ver_p + prim_p[1];
    gte_nclip_b();
    s0 = ver_p + prim_p[-1];
    gte_stopz(&sp);
    if (sp < 0) {
        bp += 2;
        s1 = ver_p + prim_p[3];
        s2 = ver_p + prim_p[5];
        goto Loop0;
    }
    gte_stsxy3_gt4(bp);
    gte_ldv0(s0);
    gte_rtps();
    s0 = (SVECTOR *)pT_head->nor_top + prim_p[-2];
    gte_ldv0(s0);
    gte_nccs();
    s0 = (SVECTOR *)pT_head->nor_top + prim_p[-8];
    s1 = (SVECTOR *)pT_head->nor_top + prim_p[-6];
    s2 = (SVECTOR *)pT_head->nor_top + prim_p[-4];
    gte_avsz4_b();
    gte_stsxy(&bp->x3);
    gte_strgb(&bp->r3);
    gte_stotz(&sp);
    gte_ldv3(s0, s1, s2);
    gte_ncct();
    s1 = ver_p + prim_p[3];
    s2 = ver_p + prim_p[5];
    if (sp < 8) {
        bp += 2;
        goto Loop0;
    }
    if (sp >= 0x2000) {
        sp = 0x1FFF;
    }
    pOT = ot + (((u32)sp >> 3) & 0x3FF);
    sp = *pOT;
    *pOT = (u32)bp & 0xFFFFFF;
    bp->tag = (sp & 0xFFFFFF) | 0xC000000;
    bp += 2;
    gte_strgb3_gt3(bp - 2);
    if (n_poly) {
        goto Loop1;
    }
}
