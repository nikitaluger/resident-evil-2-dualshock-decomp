/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char padPorts[];

s32 *func_800982B0(s32 arg0) {
    s32 *var_v0;

    var_v0 = padPorts;
    if (arg0 & 0xF0) {
        var_v0 = padPorts + 0xF0;
    }
    return var_v0;
}
