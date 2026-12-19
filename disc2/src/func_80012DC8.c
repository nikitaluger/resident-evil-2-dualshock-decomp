/* identical to func_80012DC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800D52B9;
extern s32 D_800D52E0;
extern u32 D_800D52E4;
extern u8 D_800D52ED;
extern u8 D_800D52EF[];
extern u8 D_800D52F0[];
extern u8 D_800D52F8;
s32 func_8008BFF8(u8 *arg0);

void func_80012DC8(u8 arg0, u8 *result) {
    s32 var_a2;
    u8 *var_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    var_a2 = 7;
    var_a1 = result + 7;
loop:
    temp_v0 = *var_a1;
    var_a1 -= 1;
    D_800D52F0[var_a2] = temp_v0;
    temp_v0 = var_a2;
    var_a2 -= 1;
    if (temp_v0 != 0) {
        goto loop;
    }
    if (arg0 == 2) {
        D_800D52EF[0] = 1;
        D_800D52ED = 0;
        D_800D52F0[8] = 0;
        temp_v0_2 = func_8008BFF8(D_800D52EF + 6);
        D_800D52E0 = temp_v0_2;
        if (D_800D52E4 <= (u32)temp_v0_2) {
            D_800D52B9 = 3;
        }
    } else {
        D_800D52EF[0] = 0;
    }
}
