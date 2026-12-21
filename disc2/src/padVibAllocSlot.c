/* identical to func_800397B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
u8 *padVibAllocSlot(u8 *arg0) {
    u32 var_v1;
    u8 *var_a0;

    var_a0 = arg0;
    var_v1 = 0;
loop_1:
    if (*var_a0 != 0) {
        var_v1 += 1;
        var_a0 += 0xA;
        if (var_v1 < 0x20U) {
            goto loop_1;
        }
    }
    return var_a0;
}
