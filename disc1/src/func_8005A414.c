/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 D_800D47EC;

void func_8005A414(s32 arg0) {
    s32 var_a1;
    char *var_a0;
    char *var_v1;

    var_a1 = 0x8E;
    var_v1 = &D_800D47EC;
    var_a0 = arg0 + 0x11C;
    do {
        var_v1 -= 2;
        var_a0 -= 2;
        var_a1 -= 1;
        *(u16 *)var_v1 = *(u16 *)var_a0;
    } while (var_a1 != 0);
}
