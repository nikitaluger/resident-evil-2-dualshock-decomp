void removeWeaponPartsCount();
s32 Pl_weapon_chg();
s32 findItemSlotById();
extern char gPlayerWork[];
extern u16 gEquipWeapon;
extern u8 gEquipNo;
extern u8 gEquipItemId;

/**
 * Scenario command handler that equips a weapon: reads the item id from the command stream at
 * pSce+0x1C, updates the equipped weapon id and inventory slot (0x80 = nothing equipped), and rebuilds
 * the player's weapon model. Advances the command pointer by two bytes and returns 1.
 */
s32 sceEquipWeapon(void *pSce) {
    s32 itemId;
    char *pPlayer;

    pPlayer = gPlayerWork;
    itemId = *(u8 *)(*(s32 *)((u8 *)pSce + 0x1C) + 1);
    gEquipWeapon = (gEquipWeapon & 0xF000) | itemId;
    if (itemId != 0) {
        gEquipNo = findItemSlotById(itemId);
        gEquipItemId = itemId;
    } else {
        gEquipNo = 0x80;
        gEquipItemId = 0;
    }
    removeWeaponPartsCount(pPlayer);
    Pl_weapon_chg(pPlayer);
    *(s32 *)((u8 *)pSce + 0x1C) += 2;
    return 1;
}
