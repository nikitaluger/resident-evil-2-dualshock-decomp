/* identical to func_80083010 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800D7804;
extern u8 D_800DCBEF;
extern u8 D_800DCBF4;
extern u16 D_800AB9FC[];

s32 func_80082FC8(s32 arg0, s32 arg1) {
    int named_sum;
    s16 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a2;
    s16 var_a3;
    s32 var_v0;
    u16 var_v1;
    u8 *temp_v1;

    temp_v1 = (u8 *)(((D_800DCBF4 + (D_800DCBEF * 0x10)) << 5) + (s32)D_800D7804);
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
    var_v1 = D_800AB9FC[((((s16)(var_a2 + temp_v0) % 12) << 0x10) >> 0xC) + var_a3];
    if (temp_a0 > 0) {
        var_v1 <<= temp_a0;
    } else if (temp_a0 < 0) {
        var_v1 = (u16)((s32)(var_v1 & 0xFFFF) >> -temp_a0);
    }
    return var_v1 & 0xFFFF;
}
