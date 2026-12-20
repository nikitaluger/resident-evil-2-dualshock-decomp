extern u8 gKageWork[];
void mem_cpy(u8 *arg0, u8 *arg1, s32 arg2);
s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 getClut(s32 arg0, s32 arg1);
void setPrimSemiTrans(u8 *arg0, s32 arg1);
void setPolyFT4(u8 *arg0);

/**
 * Initializes the 50-entry shadow (kage) work array: for each entry it clears the active flag, fills
 * the first FT4 primitive with the default grey colour, semi-transparency, texture page, CLUT and a
 * fixed UV rectangle, then copies that primitive into the entry's second slot.
 */
void initKagePrims(void) {
    u8 *pKage;
    u8 *pTexInfo;
    u32 count;
    u8 *pPrim;
    u16 vramId;

    pKage = gKageWork;
    count = 0x32;
    pTexInfo = gKageWork + 0x1664;
    do {
        pPrim = pKage + 0x18;
        pKage[0x0E] = 0;
        *(u32 *)(pPrim + 4) = 0x808080;
        setPolyFT4(pPrim);
        setPrimSemiTrans(pPrim, 1);
        vramId = getTPage(1, 2, (pTexInfo[0] - 0xE) << 6, 0x100);
        *(u16 *)(pPrim + 0x16) = vramId;
        vramId = getClut(0, pTexInfo[1] + 0x1E2);
        *(u16 *)(pPrim + 0x0E) = vramId;
        pPrim[0x0C] = 0x62;
        pPrim[0x0D] = 0xE1;
        pPrim[0x14] = 0x7E;
        pPrim[0x15] = 0xE1;
        pPrim[0x1C] = 0x62;
        pPrim[0x1D] = 0xFF;
        pPrim[0x24] = 0x7E;
        pPrim[0x25] = 0xFF;
        mem_cpy(pPrim + 0x28, pPrim, 0x28);
        pKage += 0x68;
        count--;
    } while (count != 0);
}
