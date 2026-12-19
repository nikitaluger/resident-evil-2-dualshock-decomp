/* identical to func_8005CDA4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_8008D148(s32);                             /* extern */

s32 func_8005CD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v0_2;

    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    if (temp_s0 != 0) {
        do {
            temp_v1 = func_8008D148((s32) (temp_a0 << 0xC) / temp_s0);
        } while (0);
        var_v0_2 = 0x1000;
        if (temp_s0 < 0) {
            var_v0_2 = 0x800;
        }
        return (var_v0_2 - temp_v1) & 0xFFF;
    }
    var_v0 = 0x400;
    if (temp_a0 > 0) {
        var_v0 = 0xC00;
    }
    return var_v0;
}


