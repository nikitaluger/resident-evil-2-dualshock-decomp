/* identical to func_800948A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800B27E0;
extern s32 D_800B2820;
extern s32 D_800B2864;

s32 *func_80094860(s32 *arg0) {
    s32 *var_a1;
    s32 *var_a1_2;
    s32 *var_a1_3;
    s32 *var_a2;
    s32 *var_a2_2;
    s32 *var_a2_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    var_a2 = arg0;
    var_a1 = &D_800B27E0;
    var_v1 = 0xF;
    do {
        temp_v0 = *var_a1;
        var_a1 += 1;
        var_v1 -= 1;
        *var_a2 = temp_v0;
        var_a2 += 1;
    } while (var_v1 != -1);
    var_a2_2 = (s8 *) arg0 + 0x40;
    var_a1_2 = &D_800B2820;
    var_v1_2 = 0xF;
    do {
        temp_v0_2 = *var_a1_2;
        var_a1_2 += 1;
        var_v1_2 -= 1;
        *var_a2_2 = temp_v0_2;
        var_a2_2 += 1;
    } while (var_v1_2 != -1);
    var_a2_3 = (s8 *) arg0 + 0x80;
    var_a1_3 = &D_800B2864;
    var_v1_3 = 0x1F;
    do {
        temp_v0_3 = *var_a1_3;
        var_a1_3 += 1;
        var_v1_3 -= 1;
        *var_a2_3 = temp_v0_3;
        var_a2_3 += 1;
    } while (var_v1_3 != -1);
    return arg0;
}
