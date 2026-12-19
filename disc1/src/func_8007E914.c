extern s32 *gSeqChannels[];

void func_8007E914(s32 arg0, s16 arg1) {
    s32 *temp_a0;
    s32 temp_v0;
    void *temp_v0_2;
    s32 *base;
    s32 temp_a0_shift;

    temp_a0_shift = arg0 << 0x10;
    base = gSeqChannels;
    temp_a0 = (s32 *)((temp_a0_shift >> 0xE) + (s32)base);
    temp_v0 = arg1 * 0xB0;
    *(u8 *)(*temp_a0 + temp_v0 + 0x14) = 1;
    temp_v0_2 = (void *)(temp_v0 + *temp_a0);
    *(s32 *)((u8 *)temp_v0_2 + 0x98) &= ~8;
}
