s16 *buildMojiSpritesFixed(s16 *arg0, s32 arg1, s32 *arg2);
s16 *buildMojiSprites(s16 *arg0, s32 arg1, s32 *arg2);

void func_800316A8(s32 *arg0) {
    s32 temp_a1;
    u32 temp_v1;
    u32 var_s1;
    s16 *temp_v0;
    s16 *var_a0;

    temp_v1 = *(u32 *)((u8 *)arg0 + 0x5C88);
    temp_v0 = (s16 *)((u8 *)arg0 + 0x5988);
    if (temp_v1 != (u32)temp_v0) {
        var_a0 = temp_v0;
        var_s1 = temp_v1;
        do {
            temp_a1 = *var_a0++;
            temp_a1 += *var_a0++ << 0x10;
            if ((*(u16 *)var_a0 & 0x200) != 0) {
                var_a0 = buildMojiSprites(var_a0, temp_a1, arg0);
            } else {
                var_a0 = buildMojiSpritesFixed(var_a0, temp_a1, arg0);
            }
        } while ((u32)var_a0 < var_s1);
    }
}
