s32 isEventFlagSet(s32 arg0, u32 arg1);
extern char gEventFlags[];
extern s32 gGameStatusFlags[];
extern s32 gDoorTransitionTimeExBattle;
extern char gItemWork[];
extern u8 gEquipNo;

/**
 * Checks whether the equipped item can be used for the given action id. Special ids
 * (0xE/0xF/0x11/0x12) test the item's remaining ammo and force the player status flag; other ids are
 * usable when nothing is equipped or the id's event flag is set. Returns 1 when usable, 0 otherwise.
 */
u32 checkEquippedItemUsable(u32 id) {
    u32 equipNo;

    if ((id == 0x12) && (isEventFlagSet((s32)&gEventFlags, 0x12) != 0)) {
        *(s32 *)((u8 *)&gDoorTransitionTimeExBattle + 4) |= 0x800000;
    }
    if ((id == 0xF) && (*(u8 *)(gItemWork + gEquipNo * 4) == 0xFF)) {
        gGameStatusFlags[0] |= 0x800000;
        return 1;
    }
    if ((id == 0x11) && (*(u8 *)(gItemWork + gEquipNo * 4) == 0xFF)) {
        gGameStatusFlags[0] |= 0x800000;
        return 1;
    }

    equipNo = gEquipNo;
    if ((equipNo != 0x80) && (isEventFlagSet((s32)&gEventFlags, id) != 0)) {
        return 1;
    }

    equipNo = 0x80;
    if (id == 0xE) {
        return (gEquipNo != 0x80) && (*(u8 *)(gItemWork + gEquipNo * 4) >= 3);
    }
    return (gEquipNo != equipNo) && (*(u8 *)(gItemWork + gEquipNo * 4) != 0);
}
