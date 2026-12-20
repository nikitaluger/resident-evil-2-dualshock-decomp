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

void copyMem16(void *arg0, void *arg1, s32 arg2);

/**
 * Builds GT3 primitives for a model part: it reserves packet space from the TMD polygon count, copies
 * each primitive's three vertices into two consecutive GT3 packets with a fixed grey colour and the
 * model's late attribute bits, and returns the next free packet pointer.
 */
u32 buildModelGt3Primitives(MODEL_WORK *pMw, u32 *G_packet, u32 Flg) {
    u32 *tmd;
    s32 polyCount;
    u32 *primPtr;
    u32 lateBits;
    POLY_GT3 *gt3;

    tmd = pMw->pTmd;
    pMw->pPacket = G_packet;
    gt3 = (POLY_GT3 *)G_packet;
    polyCount = ((TMD_MEM *)tmd)->n_poly;
    primPtr = (u32 *)tmd[6];
    G_packet += polyCount * 20;
    if (Flg == 0) {
        if (((u32)primPtr & 0xFF000000) == 0xFF000000) {
            copyMem16(gt3, (void *)(((u32)primPtr & 0x00FFFFFF) | 0x80000000), polyCount * 80);
            return (u32)G_packet;
        }
        tmd[6] = ((u32)gt3 & 0x00FFFFFF) | 0xFF000000;
    }
    lateBits = (pMw->Attribute & 0xC) << 19;
    while (polyCount-- != 0) {
        ((u8 *)gt3)[3] = 9;
        ((u8 *)gt3)[7] = 0x34;
        *(u32 *)&gt3->r0 = 0x34808080;
        *(u32 *)&gt3->u0 = primPtr[0];
        *(u32 *)&gt3->r1 = 0x00808080;
        *(u32 *)&gt3->u1 = primPtr[1] | lateBits;
        *(u32 *)&gt3->r2 = 0x00808080;
        *(u32 *)&gt3->u2 = primPtr[2];
        gt3[1] = gt3[0];
        gt3 += 2;
        do {
            primPtr += 3;
        } while (0);
    }
    return (u32)G_packet;
}
