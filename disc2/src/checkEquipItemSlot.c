/* identical to checkEquipItemSlot in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEquipItemNo;
extern u8 gFileEquipItemId;
extern u8 g_itemIdBySlot[];
extern u8 *gEquipCheckTable[];
s32 findItemSlotById(u32 arg0);

/* Checks whether the related item (typically ammo) for the currently equipped item is in the player's inventory; returns nonzero if found, zero when the save-file equipped item is 0x11. */ s32 checkEquipItemSlot(void) {
    register u8 *itemTablePtr;
    s32 itemSlot;

    itemTablePtr = *(u8 **)((u8 *)gEquipCheckTable + g_itemIdBySlot[gEquipItemNo * 4] * 8);
    itemSlot = findItemSlotById(itemTablePtr[0]);
    if (gFileEquipItemId != 0x11) {
        return itemSlot >= 0;
    }
    return 0;
}
