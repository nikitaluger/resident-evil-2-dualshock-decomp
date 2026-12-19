/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80078EBC();
extern s32 D_800AB250;
extern s32 spuTransferSaved;

u32 func_80085B2C(s32 arg0, u32 arg1) {
    u32 var_s0;

    var_s0 = arg1;
    if (var_s0 > 0x7EFF0U) {
        var_s0 = 0x7EFF0;
    }
    func_80078EBC(arg0, var_s0);
    if (spuTransferSaved == 0) {
        D_800AB250 = 0;
    }
    return var_s0;
}
