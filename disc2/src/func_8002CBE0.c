/* identical to func_8002CBC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, cd0;
    s16 x0, y0;
    u32 u0;
    u8 r1, g1, b1, cd1;
    s16 x1, y1;
    u32 u1;
    u8 r2, g2, b2, cd2;
    s16 x2, y2;
    u32 u2;
} POLY_GT3;

typedef struct {
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
} MODEL_WORK;

typedef struct {
    u32 *ver_top;
    u32 n_ver;
    u32 *nor_top;
    u32 n_nor;
    u32 *prim_top;
    u32 n_poly;
} TMD_MEM;

void func_80010778(void *arg0, void *arg1, s32 arg2);

u32 func_8002CBE0(MODEL_WORK *pMw, u32 *G_packet, u32 Flg) {
    u32 *p;
    s32 Poly_num;
    u32 *pPrim_ptr;
    u32 Late;
    POLY_GT3 *gt3;

    p = pMw->pTmd;
    pMw->pPacket = G_packet;
    gt3 = (POLY_GT3 *)G_packet;
    Poly_num = ((TMD_MEM *)p)->n_poly;
    pPrim_ptr = (u32 *)p[6];
    G_packet += Poly_num * 20;
    if (Flg == 0) {
        if (((u32)pPrim_ptr & 0xFF000000) == 0xFF000000) {
            func_80010778(gt3, (void *)(((u32)pPrim_ptr & 0x00FFFFFF) | 0x80000000), Poly_num * 80);
            return (u32)G_packet;
        }
        p[6] = ((u32)gt3 & 0x00FFFFFF) | 0xFF000000;
    }
    Late = (pMw->Attribute & 0xC) << 19;
    while (Poly_num-- != 0) {
        ((u8 *)gt3)[3] = 9;
        ((u8 *)gt3)[7] = 0x34;
        *(u32 *)&gt3->r0 = 0x34808080;
        *(u32 *)&gt3->u0 = pPrim_ptr[0];
        *(u32 *)&gt3->r1 = 0x00808080;
        *(u32 *)&gt3->u1 = pPrim_ptr[1] | Late;
        *(u32 *)&gt3->r2 = 0x00808080;
        *(u32 *)&gt3->u2 = pPrim_ptr[2];
        gt3[1] = gt3[0];
        gt3 += 2;
        do {
            pPrim_ptr += 3;
        } while (0);
    }
    return (u32)G_packet;
}
