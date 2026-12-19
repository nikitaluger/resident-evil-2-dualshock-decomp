extern u8 D_800D46AC;
extern u8 Inventory[];

u32 getEmptyItemSlot(u32 arg0) {
    u32 var_v1;
    u32 var_a2;
    s32 var_a1;
    u32 var_v0;
    u8 *pMax;

    var_v1 = 0;
    var_a2 = 0;
    pMax = &D_800D46AC;
    var_a1 = 0;
    while (1) {
        if (*(Inventory + var_a1) == 0) {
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
