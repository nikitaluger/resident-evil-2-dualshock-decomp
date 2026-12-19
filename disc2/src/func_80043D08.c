/* identical to func_80043D30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800A6E8C[];
extern u8 D_800A6E8E[];
void func_80039498(u8 arg0, s32 arg1);
void func_80039530(u8 arg0, u8 arg1, s32 arg2);
void func_800395D4(u8 arg0, u8 arg1, u8 arg2, u8 arg3);

void func_80043D08(u8 *pEm) {
    u32 row;
    s32 temp_v1;

    row = (u8)(*(u16 *)(pEm + 0x10E) - 2) * 6;
    func_80039498(D_800A6E8C[row], 0);
    temp_v1 = *(u16 *)(pEm + 0x10E) - 2;
    func_80039530(D_800A6E8C[row + 1], D_800A6E8E[temp_v1 * 6], 0);
    func_800395D4(D_800A6E8C[row + 5], D_800A6E8C[row + 3], D_800A6E8C[row + 4], D_800A6E8C[row + 1]);
}
