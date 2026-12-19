/* identical to func_8005EAAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C3B70[];
extern u8 D_800CE598[];
void func_8008FBD4(s32 *arg0, s16 *arg1, s32 arg2, s32 arg3);
void func_8005EA84(u8 *arg0) {
    s16 sp10[4];
    s32 *temp_v1_2;
    s32 *pC3;
    s32 temp_a2;
    u16 temp_v1;
    u32 var_a2;
    s32 var_a3;
    s32 acc;
    pC3 = D_800C3B70;
    temp_v1 = *(u16 *)(arg0 + 0x10E);
    if (temp_v1 & 0x100) {
        var_a2 = arg0[0x104];
        *(u16 *)(arg0 + 0x10E) = temp_v1 & 0xFEFF;
        var_a3 = 0;
        if (var_a2 >= 0x10) {
            var_a2 -= 0x10;
            var_a3 = 0x100;
        }
        temp_a2 = var_a2 << 6;
        sp10[0] = temp_a2 + 0x80;
        sp10[2] = 0x40;
        sp10[1] = var_a3;
        sp10[3] = 0x100;
        func_8008FBD4(pC3, sp10, temp_a2 + 0x40, var_a3);
        temp_v1_2 = (s32 *)((D_800CE598[0] << 6) + (&D_800CE598[0] - 0x3B0));
        acc = pC3[0];
        acc &= 0xFF000000;
        pC3[0] = acc | (*temp_v1_2 & 0xFFFFFF);
        *temp_v1_2 = (*temp_v1_2 & 0xFF000000) | ((s32)pC3 & 0xFFFFFF);
    }
}
