/* identical to func_8006A23C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEquipItemNo;
extern u8 g_fileEquipItemId;
extern u8 g_itemIdBySlot[];
extern u8 *D_800A9DDC[];
s32 findItemSlotById(u32 arg0);

s32 func_8006A23C(void) {
    register u8 *tbl_ptr;
    s32 itemIdx;

    tbl_ptr = *(u8 **)((u8 *)D_800A9DDC + g_itemIdBySlot[gEquipItemNo * 4] * 8);
    itemIdx = findItemSlotById(tbl_ptr[0]);
    if (g_fileEquipItemId != 0x11) {
        return itemIdx >= 0;
    }
    return 0;
}
