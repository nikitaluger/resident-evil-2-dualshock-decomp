extern s32 gSpuAddrShift;
extern s32 *D_800AB6F4;

s32 spuCheckAddressInUse(s32 arg0) {
    u32 temp_a0;
    u32 temp_v1;
    s32 *var_a1;
    u32 mask8000;
    u32 mask4000;
    u32 mask0FFF;

    temp_a0 = arg0 << gSpuAddrShift;
    if (D_800AB6F4 == NULL) {
        return 0;
    }
    mask8000 = 0x80000000;
    mask4000 = 0x40000000;
    mask0FFF = 0x0FFFFFFF;
    var_a1 = D_800AB6F4;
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
        if (temp_v1 >= temp_a0) {
            return 1;
        }
        if (temp_a0 < temp_v1 + var_a1[1]) {
            return 1;
        }
        var_a1 += 2;
    }
    return 0;
}
