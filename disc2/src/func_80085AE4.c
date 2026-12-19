/* identical to func_80085B2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80078E74();
extern s32 D_800AB20C;
extern s32 D_800AB210;

u32 func_80085AE4(s32 arg0, u32 arg1) {
    u32 var_s0;

    var_s0 = arg1;
    if (var_s0 > 0x7EFF0U) {
        var_s0 = 0x7EFF0;
    }
    func_80078E74(arg0, var_s0);
    if (D_800AB210 == 0) {
        D_800AB20C = 0;
    }
    return var_s0;
}
