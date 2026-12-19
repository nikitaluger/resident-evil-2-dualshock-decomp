/* identical to func_80079B40 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
u32 func_80079AF8(s32 arg0, u32 arg1) {
    s32 pad[2];
    s32 var_t1;
    s32 var_a2;
    s32 var_t0;
    u32 var_v1;
    u32 temp_a3;

    var_v1 = 0x103B;
    var_t0 = arg0 << 12;
    var_a2 = 0;
    temp_a3 = arg1 >> 5;
    arg1 &= 0x1F;
    var_t1 = arg0 * var_v1;
    if (temp_a3 != 0) {
        do {
            var_t0 = arg0 * var_v1;
            var_v1 *= 0x103B;
            var_v1 >>= 12;
            var_t1 = arg0 * var_v1;
            var_a2 += 1;
        } while (var_a2 < (s32)temp_a3);
    }
    return (u32)(var_t0 + (((u32)(var_t1 - var_t0) >> 5) * arg1)) >> 12;
}
