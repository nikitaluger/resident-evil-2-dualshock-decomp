/* identical to func_8007938C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *g_spuMemList;

s32 func_80079344(u32 arg0) {
    u32 temp_v1;
    s32 *var_a1;
    u32 mask8000;
    u32 mask4000;
    u32 mask0FFF;

    if (g_spuMemList == NULL) {
        return 0;
    }
    mask8000 = 0x80000000;
    mask4000 = 0x40000000;
    mask0FFF = 0x0FFFFFFF;
    var_a1 = g_spuMemList;
    for (;;) {
        temp_v1 = var_a1[0];
        if (temp_v1 & mask8000) {
            var_a1 += 2;
            continue;
        }
        if (temp_v1 & mask4000) {
            break;
        }
        temp_v1 &= mask0FFF;
        if (temp_v1 >= arg0) {
            return 1;
        }
        if (arg0 < temp_v1 + var_a1[1]) {
            return 1;
        }
        var_a1 += 2;
    }
    return 0;
}
