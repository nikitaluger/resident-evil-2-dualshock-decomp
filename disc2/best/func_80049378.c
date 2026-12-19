/* identical to Sort_poly_eff2 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CE598[];
extern u8 D_800DCDE8[];
extern s32 D_800DCB60[];
typedef struct { u8 b[52]; } Poly52;
typedef struct {
    u8 pad00[0x30];
    Poly52 poly[4];
} EffHead;

/**
 * Transforms and sorts two effect quads (4 vertices each) per active effect entry into the ordering table using the GTE.
 */
void func_80049378(void) {
    s32 count;
    u8 *pEff;
    u8 *pTbl;
    u32 maskFF;
    u32 mask00;
    s32 szbuf[18];
    u8 *p1;
    u8 *p2;
    u32 *pOT;
    count = 0x20;
    pEff = D_800DCDE8;
    pTbl = D_800CE598 - 0x23B4 + D_800CE598[0] * 0x1000;
    gte_SetRotMatrix(D_800DCB60);
    maskFF = 0xFF000000;
    mask00 = 0x00FFFFFF;
    do {
        if ((pEff[0x106] & 1) == 0) {
            return;
        }
        p1 = (u8 *)&((EffHead *)pEff)->poly[D_800CE598[0]];
        p2 = (u8 *)&((EffHead *)pEff)->poly[D_800CE598[0] + 2];
        gte_ldv3(pEff, pEff + 8, pEff + 0x10);
        gte_rtpt();
        gte_stsxy3_eff(p1);
        *(u32 *)(p2 + 8) = *(u32 *)(p1 + 0x20);
        gte_ldv3(pEff + 0x18, pEff + 0x20, pEff + 0x28);
        gte_rtpt();
        gte_stsxy3(p2 + 0x14, p2 + 0x20, p2 + 0x2C);
        *(u32 *)(p1 + 0x2C) = *(u32 *)(p2 + 0x14);
        gte_avsz4();
        gte_stotz(&szbuf[16]);
        if ((u32)szbuf[16] >= 0x2000) {
            szbuf[16] = 0x1FFF;
        }
        *(u32 *)(p1 + 4) &= maskFF;
        *(u32 *)(p1 + 4) = *(u32 *)(p1 + 4) | *(u32 *)(pEff + 0x110);
        *(u32 *)(p1 + 0x10) &= maskFF;
        *(u32 *)(p1 + 0x10) |= *(u32 *)(pEff + 0x114);
        *(u32 *)(p1 + 0x1C) &= maskFF;
        *(u32 *)(p1 + 0x1C) |= *(u32 *)(pEff + 0x118);
        *(u32 *)(p1 + 0x28) &= maskFF;
        *(u32 *)(p1 + 0x28) |= *(u32 *)(pEff + 0x11C);
        *(u32 *)(p2 + 4) &= maskFF;
        *(u32 *)(p2 + 4) |= *(u32 *)(p1 + 0x1C);
        *(u32 *)(p2 + 0x10) = *(u32 *)(p1 + 0x28);
        *(u32 *)(p2 + 0x1C) &= maskFF;
        *(u32 *)(p2 + 0x1C) |= *(u32 *)(pEff + 0x120);
        *(u32 *)(p2 + 0x28) &= maskFF;
        *(u32 *)(p2 + 0x28) |= *(u32 *)(pEff + 0x124);
        pOT = (u32 *)(((u32)szbuf[16] >> 3 << 2) + (u32)pTbl);
        *(u32 *)p1 = (*(u32 *)p1 & maskFF) | (*pOT & mask00);
        *pOT = (*pOT & maskFF) | ((u32)p1 & mask00);
        *(u32 *)p2 = (*(u32 *)p2 & maskFF) | (*pOT & mask00);
        *pOT = (*pOT & maskFF) | ((u32)p2 & mask00);
        pEff += 0x128;
    } while (--count != 0);
}
