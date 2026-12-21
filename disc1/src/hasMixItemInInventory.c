extern u8 gEquipNo;
extern u8 gEquipItemId;
extern u8 Inventory[];
extern u8 *Item_mix_tbl[];
s32 findItemSlotById(u32 arg0);

/* Player inventory helper: looks up the equipped item's mix-table entry, finds the ingredient item ID in the inventory, and returns whether it's present (returns 0 when the equipped item id is 0x11). Called by player action/weapon routines. */ s32 hasMixItemInInventory(void) {
    register u8 *mixEntry;
    s32 ingredientIdx;

    mixEntry = *(u8 **)((u8 *)Item_mix_tbl + Inventory[gEquipNo * 4] * 8);
    ingredientIdx = findItemSlotById(mixEntry[0]);
    if (gEquipItemId != 0x11) {
        return ingredientIdx >= 0;
    }
    return 0;
}
