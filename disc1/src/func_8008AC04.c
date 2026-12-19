/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_8008AC54(void); /* matched callee */
s32 CdSystemStatus(s32); /* matched callee */
s32 func_8008AC04(void) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = CdSystemStatus(0);
    var_v0 = temp_v0;
    if (temp_v0 == 1) {
        var_v0 = temp_v0;
        if (func_8008AC54() > 0) {
            var_v0 = 2;
        }
    }
    return var_v0;
}
