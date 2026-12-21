extern u8 gStatus[];
extern u8 *Item_mix_tbl[];
extern u8 Item_mix_num;
typedef struct { u8 f0; u8 pad[3]; } Row_D_800D4A3C;
extern Row_D_800D4A3C Inventory[];

/**
 * Checks whether the item selected in inventory slot 0x0C can be mixed with the item in slot 0x0D. On
 * a match it writes the resulting item id and icon number into the status work area and returns the
 * follow-up menu state; returns 0 when the items cannot be mixed.
 */
u32 checkItemMix(void) {
    u8 *pStatus;
    u8 *pMix;
    u32 mixItemId;
    u32 partnerItemId;
    register u32 mixCount;
    register u32 mixIndex;

    pStatus = gStatus;
    mixItemId = Inventory[pStatus[0x0C]].f0;
    partnerItemId = Inventory[pStatus[0x0D]].f0;
    mixIndex = 0;
    if ((pStatus[0x0D] != pStatus[0x0C]) && (partnerItemId != 0) && (*(u8 *)((u8 *)&Item_mix_num + mixItemId * 8) != 0)) {
        pMix = *(u8 **)((u8 *)Item_mix_tbl + mixItemId * 8);
        mixCount = *(u8 *)((u8 *)&Item_mix_num + mixItemId * 8);
        do {
            if (pMix[0] == partnerItemId) {
                goto found;
            }
            mixIndex++;
            pMix += 4;
        } while (mixIndex < mixCount);
    }
    return 0;
found:
    pStatus[0x26] = pMix[2];
    pStatus[0x27] = pMix[3];
    return pMix[1];
}
