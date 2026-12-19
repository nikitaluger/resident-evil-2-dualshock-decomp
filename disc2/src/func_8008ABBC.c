/* identical to func_8008AC04 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_8008AC0C(void); /* matched callee */
s32 func_8008B0C4(s32); /* matched callee */
s32 func_8008ABBC(void) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_8008B0C4(0);
    var_v0 = temp_v0;
    if (temp_v0 == 1) {
        var_v0 = temp_v0;
        if (func_8008AC0C() > 0) {
            var_v0 = 2;
        }
    }
    return var_v0;
}
