/* identical to func_8007E060 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *D_800EA208[];
void func_80084694(s16 arg0, s32 arg1);

void func_8007E018(s32 arg0, s32 arg1) {
    s32 *temp_s2;
    s32 temp_a1;
    s32 temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    s32 temp_shift;
    s32 *base;
    s16 temp_v0;

    temp_shift = arg0 << 0x10;
    base = D_800EA208;
    temp_s2 = (s32 *)((temp_shift >> 0xE) + (s32)base);
    temp_v0 = arg1;
    temp_s0 = temp_v0 * 0xB0;
    temp_a1 = arg1 << 8;
    temp_s1 = (void *)((u32)*temp_s2 + temp_s0);
    func_80084694((s16)(arg0 | temp_a1), temp_a1);
    *(u8 *)((u8 *)temp_s1 + 0x14) = 0;
    temp_s0_2 = (void *)(temp_s0 + (u32)*temp_s2);
    *(s32 *)((u8 *)temp_s0_2 + 0x98) &= ~2;
}
