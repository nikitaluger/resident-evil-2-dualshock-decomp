/* identical to func_800870C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800ACD20[];
extern s32 D_800ACDA8;
extern u8 D_800ACDB8;
s32 func_8008796C(s32 arg0, s32 arg1);
s32 func_80087EB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_80087078(u8 arg0, s32 arg1, s32 arg2) {
    s32 temp_s3;
    s32 temp_s5;
    s32 var_s0;
    s32 var_v0;
s32 __repair_result_var_v0;
    s32 *entry;
    s32 *base;

    temp_s3 = arg0 & 0xFF;
    base = &D_800ACD20[0];
    temp_s5 = D_800ACDA8;
    var_s0 = 3;
    entry = &base[temp_s3];
loop_1:
    D_800ACDA8 = 0;
    if ((temp_s3 != 1) && (D_800ACDB8 & 0x10)) {
        func_80087EB8(1, 0, 0, 0);
    }
    if ((arg1 != 0) && (*entry != 0) && (func_80087EB8(2, arg1, arg2, 0) != 0)) {
        goto dec;
    }
    D_800ACDA8 = temp_s5;
    __repair_result_var_v0 = func_80087EB8(arg0 & 0xFF, arg1, arg2, 0);
    if (__repair_result_var_v0 == 0) {
        var_v0 = 0;
        goto end;
    }
dec:
    var_s0 -= 1;
    var_v0 = -1;
    if (var_s0 != -1) {
        goto loop_1;
    }
    D_800ACDA8 = temp_s5;
end:
    if (var_v0 != 0) {
        return 0;
    }
    return func_8008796C(0, arg2) == 2;
}
