/* identical to func_80058704 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80041038();
s32 loadPlayerWeaponModel();
s32 findItemSlotById();
extern char gPlayerWork[];
extern u16 gGameFlagMask;
extern u8 gEquipItemNo;
extern u8 g_fileEquipItemId;

/**
 * Sets the equipped item from SCE script data, updates player weapon state, loads the weapon model,
 * and advances the script cursor.
 */
s32 sceSetEquipItem(void *pSce) {
    s32 itemId;
    char *pPlayer;

    pPlayer = gPlayerWork;
    itemId = *(u8 *)(*(s32 *)((u8 *)pSce + 0x1C) + 1);
    gGameFlagMask = (gGameFlagMask & 0xF000) | itemId;
    if (itemId != 0) {
        gEquipItemNo = findItemSlotById(itemId);
        g_fileEquipItemId = itemId;
    } else {
        gEquipItemNo = 0x80;
        g_fileEquipItemId = 0;
    }
    func_80041038(pPlayer);
    loadPlayerWeaponModel(pPlayer);
    *(s32 *)((u8 *)pSce + 0x1C) += 2;
    return 1;
}
