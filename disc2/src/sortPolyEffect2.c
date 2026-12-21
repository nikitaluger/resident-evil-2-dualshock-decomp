extern u8 gDrawBufferId[];
extern u8 g_polyEffect[];
extern s32 gCameraMatrix[];
typedef struct { u8 b[52]; } Poly52;
typedef struct {
    u8 pad00[0x30];
    Poly52 poly[4];
} EffHead;

/**
 * Transforms two effect quads per active poly-effect entry with the GTE, fixes up their colour words
 * and links both packets into the ordering table bucket chosen by the projected Z. Walks up to 32
 * entries and stops early when an entry is inactive.
 */
void sortPolyEffect2(void) {
    s32 remaining;
    u8 *pEffect;
    u8 *pOtBase;
    u32 tagMask;
    u32 addrMask;
    s32 gteScratch[18];
    u8 *pQuadA;
    u8 *pQuadB;
    u32 *pOtEntry;
    remaining = 0x20;
    pEffect = g_polyEffect;
    pOtBase = gDrawBufferId - 0x23B4 + gDrawBufferId[0] * 0x1000;
    gte_SetRotMatrix(gCameraMatrix);
    tagMask = 0xFF000000;
    addrMask = 0x00FFFFFF;
    do {
        if ((pEffect[0x106] & 1) == 0) {
            return;
        }
        pQuadA = (u8 *)&((EffHead *)pEffect)->poly[gDrawBufferId[0]];
        pQuadB = (u8 *)&((EffHead *)pEffect)->poly[gDrawBufferId[0] + 2];
        gte_ldv3(pEffect, pEffect + 8, pEffect + 0x10);
        gte_rtpt();
        gte_stsxy3_eff(pQuadA);
        *(u32 *)(pQuadB + 8) = *(u32 *)(pQuadA + 0x20);
        gte_ldv3(pEffect + 0x18, pEffect + 0x20, pEffect + 0x28);
        gte_rtpt();
        gte_stsxy3(pQuadB + 0x14, pQuadB + 0x20, pQuadB + 0x2C);
        *(u32 *)(pQuadA + 0x2C) = *(u32 *)(pQuadB + 0x14);
        gte_avsz4();
        gte_stotz(&gteScratch[16]);
        if ((u32)gteScratch[16] >= 0x2000) {
            gteScratch[16] = 0x1FFF;
        }
        *(u32 *)(pQuadA + 4) &= tagMask;
        *(u32 *)(pQuadA + 4) = *(u32 *)(pQuadA + 4) | *(u32 *)(pEffect + 0x110);
        *(u32 *)(pQuadA + 0x10) &= tagMask;
        *(u32 *)(pQuadA + 0x10) |= *(u32 *)(pEffect + 0x114);
        *(u32 *)(pQuadA + 0x1C) &= tagMask;
        *(u32 *)(pQuadA + 0x1C) |= *(u32 *)(pEffect + 0x118);
        *(u32 *)(pQuadA + 0x28) &= tagMask;
        *(u32 *)(pQuadA + 0x28) |= *(u32 *)(pEffect + 0x11C);
        *(u32 *)(pQuadB + 4) &= tagMask;
        *(u32 *)(pQuadB + 4) |= *(u32 *)(pQuadA + 0x1C);
        *(u32 *)(pQuadB + 0x10) = *(u32 *)(pQuadA + 0x28);
        *(u32 *)(pQuadB + 0x1C) &= tagMask;
        *(u32 *)(pQuadB + 0x1C) |= *(u32 *)(pEffect + 0x120);
        *(u32 *)(pQuadB + 0x28) &= tagMask;
        *(u32 *)(pQuadB + 0x28) |= *(u32 *)(pEffect + 0x124);
        pOtEntry = (u32 *)(((u32)gteScratch[16] >> 3 << 2) + (u32)pOtBase);
        *(u32 *)pQuadA = (*(u32 *)pQuadA & tagMask) | (*pOtEntry & addrMask);
        *pOtEntry = (*pOtEntry & tagMask) | ((u32)pQuadA & addrMask);
        *(u32 *)pQuadB = (*(u32 *)pQuadB & tagMask) | (*pOtEntry & addrMask);
        *pOtEntry = (*pOtEntry & tagMask) | ((u32)pQuadB & addrMask);
        pEffect += 0x128;
    } while (--remaining != 0);
}
