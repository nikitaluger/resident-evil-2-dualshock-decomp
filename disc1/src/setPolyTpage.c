/* Model-display packet views (MD_SUB): a TMD model header whose polygon count
 * lives at 0x14, and the GT3/GT4 primitive packets it emits. The halfword at
 * 0x1A of each packet is its texture-page word; bits 5-6 are the field set here. */
typedef struct {
    u8 pad0[0x1A];
    u16 tpage;
    u8 pad1C[0x0C];
} PolyGt3; /* 0x28 bytes per packet */

typedef struct {
    u8 pad0[0x1A];
    u16 tpage;
    u8 pad1C[0x18];
} PolyGt4; /* 0x34 bytes per packet */

typedef struct {
    u8 pad0[0x14];
    s32 nPoly;
} TmdMem;

/* Packet lists of one model part: the GT3 and GT4 TMD headers with their
 * matching primitive buffers, reached from the part record at +4. */
typedef struct {
    u8 pad0[4];
    TmdMem *pTmd;
    PolyGt3 *pPacket;
    TmdMem *pTmd2;
    PolyGt4 *pPacket2;
} MdSubPacketCtx;

/**
 * Applies a two-bit value to the texture-page field (bits 5-6, mask 0xFF9F) of every
 * GT3 and GT4 polygon packet of a model part. Each list has twice as many packets as
 * its TMD header has polygons; the same value is used for both lists.
 */
void setPolyTpage(MdSubPacketCtx *ctx, s32 pageBits) {
    PolyGt3 *gt3;
    PolyGt4 *gt4;
    s32 bits;
    s32 i;

    bits = pageBits;
    gt3 = ctx->pPacket;
    i = ctx->pTmd->nPoly * 2;
    gt4 = ctx->pPacket2;
    while (i--) {
        pageBits = bits << 5;
        gt3->tpage = (gt3->tpage & 0xFF9F) | pageBits;
        gt3++;
    }
    i = ctx->pTmd2->nPoly * 2;
    while (i--) {
        pageBits = bits << 5;
        gt4->tpage = (gt4->tpage & 0xFF9F) | pageBits;
        gt4++;
    }
}
