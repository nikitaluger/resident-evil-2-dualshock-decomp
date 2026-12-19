/* identical to func_80085EA0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 *D_800ABB98;
extern volatile s32 *D_800ABB9C;
extern s32 D_800ABBA0;
extern volatile s32 D_800ACCBC;
extern s32 D_800ABBA4;
s32 func_80085FA0(s32 arg0, s32 arg1);
extern volatile s32 *D_800ABB98;
extern volatile s32 *D_800ABB9C;
extern s32 D_800ABBA0;
extern s32 D_800ABBA4;
extern volatile s32 D_800ACCBC;

s32 func_80085FA0(s32 arg0, s32 arg1);

s32 func_80085E58(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 var_a1;
    s32 result;

    temp_s0 = *D_800ABB98;
    temp_s1 = (*D_800ABB9C - D_800ABBA0) & 0xFFFF;
    if (arg0 < 0) {
        return D_800ACCBC;
    }
    if (arg0 == 1) {
        return temp_s1;
    }
    if (arg0 > 0) {
        result = D_800ABBA4 - 1;
        var_a1 = result + arg0;
    } else {
        var_a1 = D_800ABBA4;
    }
    func_80085FA0(var_a1, arg0 > 0 ? arg0 - 1 : 0);
    temp_s0 = *D_800ABB98;
    func_80085FA0(D_800ACCBC + 1, 1);
    if ((temp_s0 & 0x400000) && ((temp_s0 ^ *D_800ABB98) >= 0)) {
        do {
        } while (!((temp_s0 ^ *D_800ABB98) & 0x80000000));
    }
    D_800ABBA4 = D_800ACCBC;
    result = temp_s1;
    D_800ABBA0 = *D_800ABB9C;
    return result;
}
