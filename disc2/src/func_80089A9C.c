/* identical to func_80089AE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_800C3D70[];
extern s32 D_800C3E30[];
extern s32 D_800C3E34;

void func_80089A9C(void) {
    s32 *base;
    s32 *count_ptr;
    u8 *entries_base;
    s32 *struct_ptr;
    s32 temp_a2;
    s32 var_a0;
    u8 *var_v1;
    u8 *temp_v0;

    base = D_800C3E30;
    count_ptr = base + 2;
    entries_base = (u8 *)base - 0xC0;
    temp_a2 = *(s32 *)(D_800C3D70 + (*base * 0x18));
    struct_ptr = base;
loop_1:
    if (*count_ptr > 0) {
        var_a0 = 3;
        temp_v0 = (void *)((D_800C3E30[0] * 0x18) + (s32)entries_base);
        var_v1 = (void *)((3) + (s32)temp_v0);
        *(s32 *)temp_v0 = 0;
        *(u8 *)(temp_v0 + 4) = 0;
        do {
            *(u8 *)(var_v1 + 5) = 0;
            var_a0 -= 1;
            var_v1 -= 1;
        } while (var_a0 >= 0);
        *(s32 *)(temp_v0 + 0xC) = 0;
        *(s32 *)(temp_v0 + 0x10) = 0;
        *(s32 *)(temp_v0 + 0x14) = 0;
        *struct_ptr += 1;
        if (*struct_ptr >= 8) {
            *struct_ptr = 0;
        }
        *(struct_ptr + 2) -= 1;
        if (*(s32 *)(D_800C3D70 + (*struct_ptr * 0x18)) == temp_a2) {
            goto loop_1;
        }
    }
    D_800C3E34 = D_800C3E30[0];
}
