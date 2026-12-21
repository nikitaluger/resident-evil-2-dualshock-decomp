/* identical to reloadEquippedWeaponAmmo in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char D_800A9DD8[];
extern char D_800A9DDC[];
extern char g_itemIdBySlot[];
extern char gItemSlotData[];
extern u8 gEquipItemNo;
s32 findItemSlotById(s32 arg0);
void compactInventoryItems(void);
void setItemSlotCount(s32 arg0, s32 arg1);

/**
 * Reloads the equipped weapon by moving ammo from the matching reserve inventory slot into the
 * equipped slot, consuming or clearing the reserve slot as needed.
 */
void reloadEquippedWeaponAmmo(void) {
    s32 temp;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_a0;
    u8 temp_a1;
    s32 reloadAmount;

    temp_v0 = *(g_itemIdBySlot + (gEquipItemNo * 4)) * 8;
    temp_v0 = temp_v0;
    reloadAmount = *(D_800A9DD8 + temp_v0);
    temp = *(u8 *)(*(s32 *)(D_800A9DDC + temp_v0));
    temp = findItemSlotById(temp) * 4;
    temp_v1 = temp;
    temp_a1 = *(gItemSlotData + temp_v1);
    temp_a0 = temp_a1 & 0xFF;
    if ((u32) reloadAmount < (u32) temp_a0) {
        *(gItemSlotData + temp_v1) = temp_a1 - reloadAmount;
    } else {
        *(g_itemIdBySlot + temp_v1) = 0;
        reloadAmount = temp_a0;
        compactInventoryItems();
    }
    setItemSlotCount(gEquipItemNo, *(gItemSlotData + (gEquipItemNo * 4)) + reloadAmount);
}
