/* identical to func_8008F31C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s16 D_800B1E68[];

s32 func_8008F2D4(s32 arg0, s32 arg1) {
    s32 var_v0;
    s32 var_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_v0_2;
    s32 var_v0_3;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = 0;
    var_a3 = 0;
    if (var_a1 < 0) {
        var_a2 = 1;
        var_a1 = -var_a1;
    }
    if (var_a0 < 0) {
        var_a3 = 1;
        var_a0 = -var_a0;
    }
    if ((var_a1 == 0) && (var_a0 == 0)) {
        return 0;
    }
    if (var_a0 < var_a1) {
        if (var_a0 & 0x7FE00000) {
            var_v0_2 = var_a0 / (var_a1 >> 0xA);
        } else {
            var_v0_2 = (var_a0 << 0xA) / var_a1;
        }
        var_v1 = D_800B1E68[var_v0_2];
    } else {
        if (var_a1 & 0x7FE00000) {
            var_v0_3 = var_a1 / (var_a0 >> 0xA);
        } else {
            var_v0_3 = (var_a1 << 0xA) / var_a0;
        }
        var_v1 = 0x400 - D_800B1E68[var_v0_3];
    }
    if (var_a2 != 0) {
        var_v1 = 0x800 - var_v1;
    }
    if (var_a3 != 0) {
        var_v1 = -var_v1;
    }
    return var_v1;
}
