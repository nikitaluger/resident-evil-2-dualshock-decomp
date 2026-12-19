/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800CE558;
extern s8 D_800D4230;

void func_800530C0(void) {
    char *var_v1;
    s32 var_v0;

    var_v1 = &D_800CE558;
    var_v0 = 0x20;
    do {
        *(s32 *)var_v1 = 0;
        var_v0 -= 1;
        var_v1 += 4;
    } while (var_v0 != 0);
    D_800D4230 = 0;
}
