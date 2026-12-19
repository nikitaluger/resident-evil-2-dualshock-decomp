extern s32 *spuRegs;
extern s32 D_800AB240;
extern s32 gSpuAddrShift;
extern u32 D_800AB248;
extern s32 D_800AB24C;
u32 func_80078FF4(s32 arg0, u32 arg1) {
    u32 var_a1;
    u32 temp_a3;
    var_a1 = arg1;
    if ((D_800AB240 != 0) && ((var_a1 % D_800AB248) != 0)) {
        var_a1 += D_800AB248;
        var_a1 &= ~D_800AB24C;
    }
    temp_a3 = var_a1 >> gSpuAddrShift;
    if (arg0 != -2) {
        if (arg0 == -1) {
            return temp_a3 & 0xFFFF;
        }
        goto repair_exit;
    }
    return var_a1;
repair_exit:
    *(u16 *)((arg0 * 2) + (u32)spuRegs) = temp_a3;
    return var_a1;
}
