/* identical to func_80079694 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800AB1D8;
extern u32 D_800AB240;

s32 func_8007964C(u32 arg0) {
    s32 var_a1;
    s32 var_v1;
    u16 status;

    var_a1 = -1;
    for (var_v1 = 0; var_v1 < 0x18; var_v1++) {
        if (arg0 & (1 << var_v1)) {
            var_a1 = var_v1;
            break;
        }
    }
    if (var_a1 == -1) {
        return -1;
    }
    status = *(u16 *)(D_800AB1D8 + ((var_a1 << 4) + 0xC));
    if (D_800AB240 & (1 << var_a1)) {
        if (status != 0) {
            return 1;
        }
        return 3;
    }
    return (status != 0) * 2;
}
