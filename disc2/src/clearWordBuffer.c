/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void clearWordBuffer(s32 *arg0, s32 arg1) {
    char *var_a0;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    do {
        *(s32 *)var_a0 = 0;
        var_a1 -= 1;
        var_a0 += 4;
    } while (var_a1 > 0);
}
