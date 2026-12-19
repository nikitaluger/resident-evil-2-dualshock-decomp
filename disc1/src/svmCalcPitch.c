extern s32 *gSvVagAtr;
extern u8 gSvToneBank;
extern u8 gSvCurTone;
extern u16 D_800ABA40[];

s32 svmCalcPitch(s32 arg0, s32 arg1) {
    int named_sum;
    s16 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a2;
    s16 var_a3;
    s32 var_v0;
    u16 var_v1;
    u8 *temp_v1;

    temp_v1 = (u8 *)(((gSvCurTone + (gSvToneBank * 0x10)) << 5) + (s32)gSvVagAtr);
    var_v0 = (arg1 & 0xFFFF) + temp_v1[5];
    if (var_v0 < 0) {
        var_v0 += 7;
    }
    temp_a1 = var_v0 >> 3;
    var_a3 = temp_a1;
    var_a2 = 0;
    if (temp_a1 >= 0x10) {
        var_a2 = 1;
        var_a3 = temp_a1 - 0x10;
    }
    temp_v0 = (named_sum = arg0 + 0x3C) - temp_v1[4];
    temp_a0 = ((s16)(var_a2 + temp_v0) / 12) - 5;
    var_v1 = D_800ABA40[((((s16)(var_a2 + temp_v0) % 12) << 0x10) >> 0xC) + var_a3];
    if (temp_a0 > 0) {
        var_v1 <<= temp_a0;
    } else if (temp_a0 < 0) {
        var_v1 = (u16)((s32)(var_v1 & 0xFFFF) >> -temp_a0);
    }
    return var_v1 & 0xFFFF;
}
