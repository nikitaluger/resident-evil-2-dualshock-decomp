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
    u8 r3, g3, b3, cd3;
    s16 x3, y3;
    u32 u3;
} POLY_GT4;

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

void copyMem16(void *arg0, void *arg1, s32 arg2);

/**
 * Converts one TMD polygon list into POLY_GT4 GPU packets: copies/relocates the primitive data when
 * needed, fills each packet's colour and UV words, tints the second UV word with the model attribute,
 * duplicates every packet and advances the packet cursor.
 */
u32 PresetObjectGT4_neo(MODEL_WORK *pMw, u32 *G_packet, u32 Flg) {
    u32 *p;
    s32 polyNum;
    u32 *pPrim;
    u32 lateTint;
    POLY_GT4 *pGt4;

    p = pMw->pTmd2;
    pMw->pPacket2 = G_packet;
    pGt4 = (POLY_GT4 *)G_packet;
    polyNum = ((TMD_MEM *)p)->n_poly;
    pPrim = (u32 *)p[6];
    G_packet += polyNum * 26;
    if (Flg == 0) {
        if (((u32)pPrim & 0xFF000000) == 0xFF000000) {
            copyMem16(pGt4, (void *)(((u32)pPrim & 0x00FFFFFF) | 0x80000000), polyNum * 104);
            return (u32)G_packet;
        }
        p[6] = ((u32)pGt4 & 0x00FFFFFF) | 0xFF000000;
    }
    lateTint = (pMw->Attribute & 0xC) << 19;
    while (polyNum-- != 0) {
        ((u8 *)pGt4)[3] = 0xC;
        ((u8 *)pGt4)[7] = 0x3C;
        *(u32 *)&pGt4->r0 = 0x34808080;
        *(u32 *)&pGt4->u0 = pPrim[0];
        *(u32 *)&pGt4->r1 = 0x00808080;
        *(u32 *)&pGt4->u1 = pPrim[1] | lateTint;
        *(u32 *)&pGt4->r2 = 0x00808080;
        *(u32 *)&pGt4->u2 = pPrim[2];
        *(u32 *)&pGt4->r3 = 0x00808080;
        *(u32 *)&pGt4->u3 = pPrim[3];
        pGt4[1] = pGt4[0];
        pGt4 += 2;
        do {
            pPrim += 4;
        } while (0);
    }
    return (u32)G_packet;
}
