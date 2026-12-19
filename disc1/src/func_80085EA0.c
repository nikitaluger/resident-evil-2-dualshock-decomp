extern volatile s32 *D_800ABBDC;
extern volatile s32 *D_800ABBE0;
extern s32 D_800ABBE4;
extern s32 D_800ABBE8;
extern volatile s32 D_800ACD00;

s32 func_80085FE8(s32 arg0, s32 arg1);

s32 func_80085EA0(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_a1;
    s32 result;

    temp_s0 = *D_800ABBDC;
    temp_s1 = (*D_800ABBE0 - D_800ABBE4) & 0xFFFF;
    if (arg0 < 0) {
        return D_800ACD00;
    }
    if (arg0 == 1) {
        return temp_s1;
    }
    if (arg0 > 0) {
        result = D_800ABBE8 - 1;
        var_a1 = result + arg0;
    } else {
        var_a1 = D_800ABBE8;
    }
    func_80085FE8(var_a1, arg0 > 0 ? arg0 - 1 : 0);
    temp_s0 = *D_800ABBDC;
    func_80085FE8(D_800ACD00 + 1, 1);
    if ((temp_s0 & 0x400000) && ((temp_s0 ^ *D_800ABBDC) >= 0)) {
        do {
        } while (!((temp_s0 ^ *D_800ABBDC) & 0x80000000));
    }
    D_800ABBE8 = D_800ACD00;
    result = temp_s1;
    D_800ABBE4 = *D_800ABBE0;
    return result;
}
