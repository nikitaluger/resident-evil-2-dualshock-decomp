/* identical to func_8005A414 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern u16 gSceWorkVar;

void func_8005A3EC(s32 arg0) {
    s32 var_a1;
    char *var_a0;
    char *var_v1;

    var_a1 = 0x8E;
    var_v1 = &gSceWorkVar;
    var_a0 = arg0 + 0x11C;
    do {
        var_v1 -= 2;
        var_a0 -= 2;
        var_a1 -= 1;
        *(u16 *)var_v1 = *(u16 *)var_a0;
    } while (var_a1 != 0);
}
