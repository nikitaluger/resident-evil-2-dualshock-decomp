/* identical to func_800948A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 g_mdecQuantTableY;
extern s32 g_mdecQuantTableC;
extern s32 g_mdecQuantTableYC;

/**
 * Copies the static MDEC quantization tables (luma 16, chroma 16, combined 32
 * s32 entries) into the caller's destination buffer; returns the buffer.
 */
s32 *mdecCopyQuantTables(s32 *arg0) {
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
    var_a1 = &g_mdecQuantTableY;
    var_v1 = 0xF;
    do {
        temp_v0 = *var_a1;
        var_a1 += 1;
        var_v1 -= 1;
        *var_a2 = temp_v0;
        var_a2 += 1;
    } while (var_v1 != -1);
    var_a2_2 = (s8 *) arg0 + 0x40;
    var_a1_2 = &g_mdecQuantTableC;
    var_v1_2 = 0xF;
    do {
        temp_v0_2 = *var_a1_2;
        var_a1_2 += 1;
        var_v1_2 -= 1;
        *var_a2_2 = temp_v0_2;
        var_a2_2 += 1;
    } while (var_v1_2 != -1);
    var_a2_3 = (s8 *) arg0 + 0x80;
    var_a1_3 = &g_mdecQuantTableYC;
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
