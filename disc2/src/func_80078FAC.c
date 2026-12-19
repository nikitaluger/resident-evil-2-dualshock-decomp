/* identical to func_80078FF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800AB1D8;
extern s32 D_800AB1FC;
extern s32 D_800AB200;
extern u32 D_800AB204;
extern s32 D_800AB208;
u32 func_80078FAC(s32 arg0, u32 arg1) {
    u32 var_a1;
    u32 temp_a3;
    var_a1 = arg1;
    if ((D_800AB1FC != 0) && ((var_a1 % D_800AB204) != 0)) {
        var_a1 += D_800AB204;
        var_a1 &= ~D_800AB208;
    }
    temp_a3 = var_a1 >> D_800AB200;
    if (arg0 != -2) {
        if (arg0 == -1) {
            return temp_a3 & 0xFFFF;
        }
        goto repair_exit;
    }
    return var_a1;
repair_exit:
    *(u16 *)((arg0 * 2) + (u32)D_800AB1D8) = temp_a3;
    return var_a1;
}
