/* identical to func_80012D30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D52ED;
extern u8 D_800D52EF[];
extern u8 D_800D52F0[];
extern s32 func_80012DC8;
s32 func_8008AC0C(void);
void func_8008CC30(void *arg0);

void func_80012D30(u8 arg0, u8 *result) {
    s32 var_a2;
    u8 *var_a1;
    s32 temp_v0;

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
        D_800D52EF[0]++;
        D_800D52ED = 0;
        if (func_8008AC0C() == 0) {
            func_8008CC30(&func_80012DC8);
        }
    } else {
        D_800D52EF[0] = 0;
    }
}
