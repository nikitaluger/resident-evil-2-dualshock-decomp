/* identical to func_8008D190 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gAtan12Table;

/**
 * Computes a 12-bit CORDIC arctangent approximation from the input slope value and returns the
 * resulting angle.
 */
s32 atan12(s32 y) {
    s32 sp[42];
    s32 *var_a3;
    s32 *var_t0;
    s32 *var_t1;
    s32 temp_v1;
    s32 var_a2;
    s32 *var_a1;

    var_a2 = 0;
    var_t1 = &sp[29];
    var_t0 = &gAtan12Table;
    var_a3 = &sp[15];
    var_a1 = sp;
    sp[0] = 0x1000;
    sp[14] = y;
    sp[28] = 0;
__repair_rows:
    {
        temp_v1 = *(s32 *)((u8 *)var_a1 + 0x38);
        if (temp_v1 < 0) {
            *(s32 *)((u8 *)var_a1 + 4) = *(s32 *)var_a1 - (temp_v1 >> var_a2);
            *var_a3 = *(s32 *)((u8 *)var_a1 + 0x38) + (*(s32 *)var_a1 >> var_a2);
            *var_t1 = *(s32 *)((u8 *)var_a1 + 0x70) - *var_t0;
        } else {
            *(s32 *)((u8 *)var_a1 + 4) = *(s32 *)var_a1 + (temp_v1 >> var_a2);
            *var_a3 = *(s32 *)((u8 *)var_a1 + 0x38) - (*(s32 *)var_a1 >> var_a2);
            *var_t1 = *(s32 *)((u8 *)var_a1 + 0x70) + *var_t0;
        }
        var_t1 += 1;
        var_t0 += 1;
        var_a3 += 1;
        var_a2 += 1;
        var_a1 += 1;
        if (var_a2 < 0xC) {
            goto __repair_rows;
        }
    }
    return sp[40];
}
