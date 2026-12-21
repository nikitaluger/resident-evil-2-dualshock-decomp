/* identical to textureMoveAll in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Scrolls UV texture coordinates across all GT3 and GT4 polygons of a model, applying a texture page and CLUT offset to each primitive. */ void textureMoveAll(u8 *pModelWork, u16 texPage, u32 uvMove, s16 clutPlus) {
    u8 *pGt3;
    u8 *pGt4;
    u32 gt4PolyCnt;
    u32 gt3PrevCnt;
    u32 gt3PolyN;
    u32 gt4PrevCnt;

    pGt3 = *(u8 **)(pModelWork + 8);
    pGt4 = *(u8 **)(pModelWork + 0x10);
    gt4PolyCnt = *(s32 *)(*(u8 **)(pModelWork + 4) + 0x14) * 2;
    gt3PolyN = gt4PolyCnt;
    gt4PolyCnt--;
    if (gt3PolyN != 0) {
        do {
            pGt3[0x0C] += uvMove;
            pGt3[0x0D] += uvMove >> 16;
            pGt3[0x18] += uvMove;
            pGt3[0x19] += uvMove >> 16;
            pGt3[0x24] += uvMove;
            pGt3[0x25] += uvMove >> 16;
            *(u16 *)(pGt3 + 0x1A) = (*(u16 *)(pGt3 + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(pGt3 + 0x0E) = (*(u16 *)(pGt3 + 0x0E) & 0x803F) | (clutPlus << 6);
            pGt3 += 0x28;
            gt3PrevCnt = gt4PolyCnt;
            gt4PolyCnt--;
        } while (gt3PrevCnt != 0);
    }
    gt4PolyCnt = *(s32 *)(*(u8 **)(pModelWork + 0x0C) + 0x14) * 2;
    gt3PolyN = gt4PolyCnt;
    gt4PolyCnt--;
    if (gt3PolyN != 0) {
        do {
            pGt4[0x0C] += uvMove;
            pGt4[0x0D] += uvMove >> 16;
            pGt4[0x18] += uvMove;
            pGt4[0x19] += uvMove >> 16;
            pGt4[0x24] += uvMove;
            pGt4[0x25] += uvMove >> 16;
            pGt4[0x30] += uvMove;
            pGt4[0x31] += uvMove >> 16;
            *(u16 *)(pGt4 + 0x1A) = (*(u16 *)(pGt4 + 0x1A) & 0xFFE0) | (texPage & 0x1F);
            *(u16 *)(pGt4 + 0x0E) = (*(u16 *)(pGt4 + 0x0E) & 0x803F) | (clutPlus << 6);
            pGt4 += 0x34;
            gt4PrevCnt = gt4PolyCnt;
            gt4PolyCnt--;
        } while (gt4PrevCnt != 0);
    }
}
