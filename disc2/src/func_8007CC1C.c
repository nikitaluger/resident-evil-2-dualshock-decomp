/* identical to func_8007CC64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800EA208[];

void func_8007CC1C(s32 arg0, s16 arg1) {
    s32 *temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    s32 temp_shift;
    s32 *base;

    temp_shift = arg0 << 0x10;
    base = D_800EA208;
    temp_a0 = (s32 *)((temp_shift >> 0xE) + (s32)base);
    temp_a2 = arg1 * 0xB0;
    temp_v1 = (void *)((u32)*temp_a0 + temp_a2);
    temp_a1 = *(s32 *)((u8 *)temp_v1 + 0x98);
    if (temp_a1 & 0x204) {
        goto end;
    }
    if (temp_a1 & 0x100) {
        goto end;
    }
    *(s32 *)((u8 *)temp_v1 + 0x98) = temp_a1 & ~2;
    temp_v1_2 = (void *)(temp_a2 + (u32)*temp_a0);
    *(s32 *)((u8 *)temp_v1_2 + 0x98) |= 8;
    temp_v1_3 = (void *)(temp_a2 + (u32)*temp_a0);
    *(s32 *)((u8 *)temp_v1_3 + 0x98) |= 1;
end:
    ;
}
