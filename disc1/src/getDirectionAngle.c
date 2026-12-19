/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s16 func_8008D190(s32, s16, s16, s16);              /* extern */

s32 getDirectionAngle(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_v0;
    s32 var_v0_2;

    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    var_v0 = (temp_a0 > 0) ? 0xC00 : 0x400;
    if (temp_s0 != 0) {
        temp_v1 = (s16) func_8008D190((s32) (temp_a0 << 0xC) / temp_s0, arg1, arg2, arg3);
        var_v0 = (((temp_s0 < 0) ? 0x800 : 0x1000) - temp_v1) & 0xFFF;
    }
    return var_v0;
}



