/* identical to findInventorySlot in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D4664;
extern u8 g_itemIdBySlot[];

u32 findInventorySlot(u32 arg0) {
    u32 var_v1;
    u32 var_a2;
    s32 var_a1;
    u32 var_v0;
    u8 *pMax;

    var_v1 = 0;
    var_a2 = 0;
    pMax = &D_800D4664;
    var_a1 = 0;
    while (1) {
        if (*(g_itemIdBySlot + var_a1) == 0) {
            var_a2 += 1;
            if (arg0 == 0) {
                return var_v1;
            }
        }
        var_a1 += 4;
        var_v1 += 1;
        if (var_v1 >= *pMax) {
            var_v0 = -1U;
            if (arg0 != 0) {
                var_v0 = var_a2;
            }
            return var_v0;
        }
    }
}
