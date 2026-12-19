extern u8 D_800D5BF8;
extern u8 D_800D5BFA;
extern u8 D_800D4A3C[];
extern u8 *D_800A9E20[];
s32 findItemSlotById(u32 arg0);

s32 func_8006A23C(void) {
    register u8 *tbl_ptr;
    s32 itemIdx;

    tbl_ptr = *(u8 **)((u8 *)D_800A9E20 + D_800D4A3C[D_800D5BF8 * 4] * 8);
    itemIdx = findItemSlotById(tbl_ptr[0]);
    if (D_800D5BFA != 0x11) {
        return itemIdx >= 0;
    }
    return 0;
}
