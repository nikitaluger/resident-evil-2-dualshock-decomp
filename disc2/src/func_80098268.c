/* identical to func_800982B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern char D_800C4120[];

s32 *func_80098268(s32 arg0) {
    s32 *var_v0;

    var_v0 = D_800C4120;
    if (arg0 & 0xF0) {
        var_v0 = D_800C4120 + 0xF0;
    }
    return var_v0;
}
