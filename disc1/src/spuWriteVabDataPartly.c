/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 func_80078EBC();
u16 func_80078FF4();
extern u16 spuTransferAddr;
extern s32 gSpuAddrShift;
extern s32 D_800AB250;
extern s32 spuTransferSaved;

u32 spuWriteVabDataPartly(s32 arg0, u32 arg1) {
    s32 temp_s0;
    u32 var_s1;

    var_s1 = arg1;
    if (var_s1 > 0x7EFF0U) {
        var_s1 = 0x7EFF0;
    }
    temp_s0 = spuTransferAddr << gSpuAddrShift;
    func_80078EBC(arg0, var_s1);
    spuTransferAddr = func_80078FF4(-1, temp_s0 + var_s1);
    if (spuTransferSaved == 0) {
        D_800AB250 = 0;
    }
    return var_s1;
}
