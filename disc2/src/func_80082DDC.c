/* identical to func_80082E24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008270C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

void func_80082DDC(s16 arg0, s16 arg1, u16 arg2, s32 arg3, u16 arg4, u16 arg5) {
    u16 var_v1;
    u16 var_a1;
    u32 temp_a1;
    u32 temp_v1;

    temp_a1 = arg4 & 0xFFFF;
    temp_v1 = arg5 & 0xFFFF;
    if (temp_a1 == temp_v1) {
        var_v1 = 0x40;
        var_a1 = arg4;
    } else if (temp_v1 < temp_a1) {
        var_a1 = arg4;
        var_v1 = (s32)(temp_v1 << 6) / (s32)temp_a1;
    } else {
        var_a1 = arg5;
        var_v1 = 0x7F - ((s32)(temp_a1 << 6) / (s32)temp_v1);
    }
    func_8008270C(0x21, arg0, arg1, arg2 & 0xFFFF, var_a1 & 0xFFFF, var_v1 & 0xFFFF);
}
