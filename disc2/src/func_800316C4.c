/* identical to func_800316A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s16 *func_80031750(s16 *arg0, s32 arg1, s32 *arg2);
s16 *func_800318C0(s16 *arg0, s32 arg1, s32 *arg2);

void func_800316C4(s32 *arg0) {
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
                var_a0 = func_800318C0(var_a0, temp_a1, arg0);
            } else {
                var_a0 = func_80031750(var_a0, temp_a1, arg0);
            }
        } while ((u32)var_a0 < var_s1);
    }
}
