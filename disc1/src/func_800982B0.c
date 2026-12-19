/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char D_800C4168[];

s32 *func_800982B0(s32 arg0) {
    s32 *var_v0;

    var_v0 = D_800C4168;
    if (arg0 & 0xF0) {
        var_v0 = D_800C4168 + 0xF0;
    }
    return var_v0;
}
