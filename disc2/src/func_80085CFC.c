/* identical to func_80085D44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80078E74();
u16 func_80078FAC();
extern u16 D_800AB1F0;
extern s32 D_800AB200;
extern s32 D_800AB20C;
extern s32 D_800AB210;

u32 func_80085CFC(s32 arg0, u32 arg1) {
    s32 temp_s0;
    u32 var_s1;

    var_s1 = arg1;
    if (var_s1 > 0x7EFF0U) {
        var_s1 = 0x7EFF0;
    }
    temp_s0 = D_800AB1F0 << D_800AB200;
    func_80078E74(arg0, var_s1);
    D_800AB1F0 = func_80078FAC(-1, temp_s0 + var_s1);
    if (D_800AB210 == 0) {
        D_800AB20C = 0;
    }
    return var_s1;
}
