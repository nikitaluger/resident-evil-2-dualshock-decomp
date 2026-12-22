s32 checkBitFlag(s32 arg0, u32 arg1);
extern char gItemHaveFlags[];
extern s32 gGameStatusFlag[];
extern s32 D_800CFB8C;
extern char gItemSlotData[];
extern u8 gEquipItemNo;

/* Returns whether the player can use the given item id: special-cases the knife (0xE), two handgun/ammo ids (0xF, 0x11) and the herb (0x12), otherwise checks the item-have flag and the equipped-slot data byte */ u32 checkItemAvailable(u32 id) {
    u32 equip_no;

    if ((id == 0x12) && (checkBitFlag((s32)&gItemHaveFlags, 0x12) != 0)) {
        *(s32 *)((u8 *)&D_800CFB8C + 4) |= 0x800000;
    }
    if ((id == 0xF) && (*(u8 *)(gItemSlotData + gEquipItemNo * 4) == 0xFF)) {
        gGameStatusFlag[0] |= 0x800000;
        return 1;
    }
    if ((id == 0x11) && (*(u8 *)(gItemSlotData + gEquipItemNo * 4) == 0xFF)) {
        gGameStatusFlag[0] |= 0x800000;
        return 1;
    }

    equip_no = gEquipItemNo;
    if ((equip_no != 0x80) && (checkBitFlag((s32)&gItemHaveFlags, id) != 0)) {
        return 1;
    }

    equip_no = 0x80;
    if (id == 0xE) {
        return (gEquipItemNo != 0x80) && (*(u8 *)(gItemSlotData + gEquipItemNo * 4) >= 3);
    }
    return (gEquipItemNo != equip_no) && (*(u8 *)(gItemSlotData + gEquipItemNo * 4) != 0);
}
