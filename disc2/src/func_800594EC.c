/* identical to func_80059514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80079F68(s16);
void func_8007EAB0(s16);
s32 func_8007A474(s8, s32);
s32 func_8007F310(s32);
void func_80084E78(s8);
extern s8 D_800C43C8;
extern u8 D_800D4C00[];
extern u8 D_800D7578[];
extern s8 D_800D757A;
extern s32 D_800D7592;
extern s32 D_800EAD9C;
extern s32 D_800EADF8;

void func_800594EC(void) {
    s32 var_s1;
    s8 *var_s0;
    s8 *var_s0_2;
    s8 temp_a0;
    s8 temp_a0_2;
    s32 minus_one;

    var_s0 = &D_800D757A;
    var_s1 = 0;
    D_800EADF8 = 0;
    D_800EAD9C = 0;
    D_800C43C8 = 0;
    do {
        if (D_800D7578[var_s1] != 0) {
            if ((func_8007A474(*var_s0, 0) << 0x10) != 0) {
                func_8007EAB0((s16) *var_s0);
            }
            D_800D7578[var_s1] = 0;
        }
        temp_a0 = *var_s0;
        if (temp_a0 >= 0) {
            func_80079F68((s16) temp_a0);
            (&D_800D757A)[var_s1] = -1;
        }
        var_s0 += 8;
        var_s1 += 8;
    } while ((u32) var_s0 < (u32) &D_800D7592);
    func_8007F310(0);
    minus_one = -1;
    var_s0_2 = D_800D4C00;
    do {
        temp_a0_2 = *var_s0_2;
        if (temp_a0_2 != minus_one) {
            func_80084E78(temp_a0_2);
            *var_s0_2 = minus_one;
        }
        var_s0_2 += 1;
    } while ((u32) var_s0_2 < (u32) (D_800D4C00 + 7));
}
