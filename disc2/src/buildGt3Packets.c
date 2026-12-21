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

void copyWords16(void *arg0, void *arg1, s32 arg2);

/**
 * Builds POLY_GT3 GPU packets from a TMD model's triangle primitives into the supplied packet buffer,
 * records the buffer in the model work and returns the end of the packet area. With Flg 0 it either
 * copies the existing primitive block or points the TMD at the new packets; otherwise it fills each
 * GT3 with the fixed colour words and texture words, folding the model attribute bits into the texture
 * page.
 */
u32 buildGt3Packets(MODEL_WORK *pMw, u32 *G_packet, u32 Flg) {
    u32 *pTmdTop;
    s32 polyCount;
    u32 *pPrimData;
    u32 attrBits;
    POLY_GT3 *pGt3Poly;

    pTmdTop = pMw->pTmd;
    pMw->pPacket = G_packet;
    pGt3Poly = (POLY_GT3 *)G_packet;
    polyCount = ((TMD_MEM *)pTmdTop)->n_poly;
    pPrimData = (u32 *)pTmdTop[6];
    G_packet += polyCount * 20;
    if (Flg == 0) {
        if (((u32)pPrimData & 0xFF000000) == 0xFF000000) {
            copyWords16(pGt3Poly, (void *)(((u32)pPrimData & 0x00FFFFFF) | 0x80000000), polyCount * 80);
            return (u32)G_packet;
        }
        pTmdTop[6] = ((u32)pGt3Poly & 0x00FFFFFF) | 0xFF000000;
    }
    attrBits = (pMw->Attribute & 0xC) << 19;
    while (polyCount-- != 0) {
        ((u8 *)pGt3Poly)[3] = 9;
        ((u8 *)pGt3Poly)[7] = 0x34;
        *(u32 *)&pGt3Poly->r0 = 0x34808080;
        *(u32 *)&pGt3Poly->u0 = pPrimData[0];
        *(u32 *)&pGt3Poly->r1 = 0x00808080;
        *(u32 *)&pGt3Poly->u1 = pPrimData[1] | attrBits;
        *(u32 *)&pGt3Poly->r2 = 0x00808080;
        *(u32 *)&pGt3Poly->u2 = pPrimData[2];
        pGt3Poly[1] = pGt3Poly[0];
        pGt3Poly += 2;
        do {
            pPrimData += 3;
        } while (0);
    }
    return (u32)G_packet;
}
