/* identical to func_800639A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800D7600;
extern u16 D_800DFA90;
extern s16 D_800CFCF4;
void func_80015558(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

void func_80063978(u8 *arg0) {
    s16 temp_v0;
    s32 var_a3;
    s32 var_a1;
    s32 var_a2;
    u16 temp_v1;
    u16 temp_d;
    void *p;

    p = D_800D7600;
    temp_d = D_800DFA90;
    if (arg0[6] == 0) {
        *(s16 *)(arg0 + 0x158) = 0x3C;
    }
    temp_v0 = *(s16 *)(arg0 + 0x158);
    if (temp_v0 != 0) {
        *(s16 *)(arg0 + 0x158) = temp_v0 - 1;
    }
    temp_v1 = *(u16 *)(arg0 + 0x21E);
    if (temp_v1 < 0xC8U) {
        *(s32 *)(arg0 + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(arg0 + 0x158) < 0x1E) && (temp_v1 >= 0x3E9U)) {
        *(s32 *)(arg0 + 4) = 0xD01;
        return;
    }
    if ((*(u16 *)(arg0 + 0x21E) >= 0x2BDU) && (D_800CFCF4 >= 0x65)) {
        *(s32 *)(arg0 + 4) = 0xD01;
    }
    if (*(s16 *)(arg0 + 0x158) == 0) {
        *(s32 *)(arg0 + 4) = 0xD01;
    }
    if ((temp_d < 0x5DC) && ((*(s32 *)(arg0 + 0x110) & 1) == 0)) {
        var_a3 = 0x30;
        var_a1 = *(s32 *)((u8 *)p + 0x38);
        var_a2 = *(s32 *)(arg0 + 0x40);
        func_80015558(arg0, var_a1, var_a2, var_a3);
    } else {
        var_a1 = *(s16 *)(arg0 + 0x1C4);
        var_a2 = *(s16 *)(arg0 + 0x1C6);
        var_a3 = -0x30;
        func_80015558(arg0, var_a1, var_a2, var_a3);
    }
}
