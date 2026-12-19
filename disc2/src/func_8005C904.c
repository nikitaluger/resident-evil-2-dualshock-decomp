/* identical to func_8005C92C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char D_800D4C58[];

s32 func_8005C904(s32 arg0, s32 arg1) {
    s32 var_v0;
    u32 temp_v1;
    u8 temp_a0;

    temp_a0 = *(D_800D4C58 + ((arg0 & 0xFF) * 2));
    temp_v1 = arg1 & 7;
    if (temp_v1 < temp_a0) {
        return 1;
    }
    var_v0 = 0;
    if (temp_a0 == temp_v1) {
        if (arg1 & 8) {
            var_v0 = 1;
        }
    }
    return var_v0;
}


