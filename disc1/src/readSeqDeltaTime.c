extern s32 *gSeqChannels[];

s32 readSeqDeltaTime(s32 arg0, s16 arg1) {
    s32 temp_v0;
    s32 var_v0;
    u8 *temp_v1;
    u8 *temp_v1_3;
    u8 temp_v1_2;
    s32 var_a0;
    void *temp_a1;
    s32 temp_shift;
    s32 *base;

    temp_shift = arg0 << 0x10;
    base = gSeqChannels;
    temp_a1 = (void *)((u32)*(s32 *)((temp_shift >> 0xE) + (s32)base) + arg1 * 0xB0);
    temp_v1 = *(u8 **)temp_a1;
    *(u8 **)temp_a1 = temp_v1 + 1;
    var_a0 = *temp_v1;
    if (var_a0 == 0)
    {
        return 0;
    }
    if (var_a0 & 0x80)
    {
        var_a0 &= 0x7F;
        do
        {
            temp_v1_3 = *(u8 **)temp_a1;
            *(u8 **)temp_a1 = temp_v1_3 + 1;
            temp_v1_2 = *temp_v1_3;
            var_a0 = (var_a0 << 7) + (temp_v1_2 & 0x7F);
        } while (temp_v1_2 & 0x80);
        var_v0 = var_a0 * 4;
    }
    else
    {
      var_v0 = var_a0 * 4;
    }
    temp_v0 = (var_v0 + var_a0) * 2;
    *(s32 *)((u8 *)temp_a1 + 0x88) += temp_v0;
    return temp_v0;
}
