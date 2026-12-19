/* identical to func_8008BCF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 2) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void CdMemcpy(u8 *arg0, u8 *arg1) {
    s32 var_v1;
    u8 *var_a0;
    u8 *var_a1;
    u8 temp_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 != NULL) {
        var_v1 = 0;
        if (var_a0 != NULL) {
            do {
                temp_v0 = *var_a1;
                var_a1 += 1;
                var_v1 += 1;
                *var_a0 = temp_v0;
                var_a0 += 1;
            } while (var_v1 < 4);
        }
    } else if (var_a0 != NULL) {
        *var_a0 = 0;
    }
}
