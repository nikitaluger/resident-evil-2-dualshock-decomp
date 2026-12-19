/* identical to func_8006A23C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D5BB0;
extern u8 D_800D5BB2;
extern u8 D_800D49F4[];
extern u8 *D_800A9DDC[];
s32 func_800696CC(u32 arg0);

s32 func_8006A23C(void) {
    register u8 *tbl_ptr;
    s32 itemIdx;

    tbl_ptr = *(u8 **)((u8 *)D_800A9DDC + D_800D49F4[D_800D5BB0 * 4] * 8);
    itemIdx = func_800696CC(tbl_ptr[0]);
    if (D_800D5BB2 != 0x11) {
        return itemIdx >= 0;
    }
    return 0;
}
