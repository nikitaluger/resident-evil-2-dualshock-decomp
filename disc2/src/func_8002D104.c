typedef struct {
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    SVECTOR *vecbase;
    u8 pad04[4];
    void *unk_08;
    u8 pad0C[4];
    s16 *idx;
    s32 count;
} S_arg0;

typedef struct {
    u16 x, y;
    u8 r0, g0, b0, code;
} POLY_GT3_like;

extern u8 D_800CE598[];

void func_8002D104(S_arg0 *arg0, u8 *bp, s32 Cv, s32 D0) {
    SVECTOR *sp;
    s16 *p_prim;
    u8 *ot;
    u8 *tmp;
    SVECTOR *s1;
    SVECTOR *s2;
    SVECTOR *s3;
    s32 D2;

    sp = arg0->vecbase;
    p_prim = arg0->idx;
    ot = (u8 *)D_800CE598 - 0x23B4 + D_800CE598[0] * 0x1000;
    *(u8 *)((u8 *)&Cv + 3) = 0x34 | (D0 << 1);
    D0 = arg0->count;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

Loop0:
    if (D0 == 0) {
        return;
    }
Loop1:
    gte_ldv3(s3, s1, s2);
    p_prim += 6;
    D0--;
    gte_rtpt_b();
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];
    gte_nclip_b();
    s3 = sp + p_prim[1];
    gte_stflg_m(&D2);
    if (D2 < 0) {
        bp += 0x50;
        goto Loop0;
    }
    gte_avsz3_b();
    *(u32 *)(bp + 4) = Cv;
    gte_stsxy3_gt3(bp);
    gte_stotz_m(&D2);
    if (D2 >= 0x2000) {
        D2 = 8191;
    }
    tmp = ot + ((((u32)D2 >> 3) & 0x3FF) << 2);
    D2 = *(s32 *)tmp;
    *(u32 *)tmp = (u32)bp & 0xFFFFFF;
    *(u32 *)bp = (D2 & 0xFFFFFF) | 0x9000000;
    bp += 0x50;
    if (D0 != 0) {
        goto Loop1;
    }
}
