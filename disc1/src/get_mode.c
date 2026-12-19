extern u8 gGpuScreenInfo;
s32 get_mode(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    s32 var_v1;
    s32 var_t1;
    if ((u32) (gGpuScreenInfo - 1) < 2U) {
        var_v1 = 0xE1000000;
        if (arg1 != 0) {
            var_v1 = 0xE1000800;
        }
        var_v0 = arg2 & 0x27FF;
        if (arg0 != 0) {
            var_v0 |= 0x1000;
        }
        var_t1 = var_v0;
        var_v0 = var_v1 | var_t1;
    } else {
        var_v1 = 0xE1000000;
        if (arg1 != 0) {
            var_v1 = 0xE1000200;
        }
        var_v0 = arg2 & 0x9FF;
        if (arg0 != 0) {
            var_v0 |= 0x400;
        }
        var_t1 = var_v0;
        var_v0 = var_v1 | var_t1;
    }
    return var_v0;
}
