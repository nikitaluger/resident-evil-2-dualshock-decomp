/* identical to func_80085A6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800DCC20[];
extern s32 D_800EADA8[];
extern s32 D_800EAD58[];
void func_800796E0(s32 arg0);
s32 func_80085B44(s32 arg0);
s32 func_80085AE4(s32 arg0, u32 arg1);
void func_800826C8(s32 arg0);

s16 func_80085A24(s32 arg0, s16 arg1) {
    s32 temp_s1;
    s32 temp_s0;

    if ((arg1 >= 0) && (arg1 < 0x11)) {
        if (D_800DCC20[arg1] == 2) {
            temp_s1 = arg1 * 4;
            temp_s0 = *(s32 *)((u8 *)D_800EADA8 + temp_s1);
            func_800796E0(0);
            func_80085B44(temp_s0);
            func_80085AE4(arg0, *(s32 *)((u8 *)D_800EAD58 + temp_s1));
            D_800DCC20[arg1] = 1;
            return arg1;
        }
    }
    func_800826C8(0);
    return -1;
}
