extern s8 D_800D5301;
extern s32 D_800D5328;
extern u32 D_800D532C;
extern u8 D_800D5335;
extern u8 D_800D5337[];
extern u8 D_800D5338[];
extern u8 D_800D5340;
s32 CdPosToInt(u8 *arg0);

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
    D_800D5338[var_a2] = temp_v0;
    temp_v0 = var_a2;
    var_a2 -= 1;
    if (temp_v0 != 0) {
        goto loop;
    }
    if (arg0 == 2) {
        D_800D5337[0] = 1;
        D_800D5335 = 0;
        D_800D5338[8] = 0;
        temp_v0_2 = CdPosToInt(D_800D5337 + 6);
        D_800D5328 = temp_v0_2;
        if (D_800D532C <= (u32)temp_v0_2) {
            D_800D5301 = 3;
        }
    } else {
        D_800D5337[0] = 0;
    }
}
