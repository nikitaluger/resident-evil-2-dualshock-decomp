/* identical to func_80060EE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800D7600;
extern u16 D_800DFA90;
u8 *func_800659E4(u8 *arg0);
u32 func_80065AF0(u8 *arg0, u8 *arg1);

void func_80060EBC(u8 *arg0, s32 arg1) {
    u8 *var_a2;
    s32 temp_a1;
    u16 temp_s1;
    s32 temp_diff;
    u32 temp_a0;
    u16 temp_flags;

    var_a2 = D_800D7600;
    temp_a1 = arg1 & 0xF;
    temp_s1 = D_800DFA90;
    if (temp_a1 == 0xA) {
        var_a2 = func_800659E4(arg0);
        if (var_a2 != NULL) {
            if (*(s16 *)(var_a2 + 0x156) < 0) {
                var_a2 = (u8 *)func_80065AF0(arg0, var_a2);
            }
        }
    }
    if (var_a2 != NULL) {
        temp_diff = *(s32 *)(var_a2 + 0x3C) - *(s32 *)(arg0 + 0x3C);
        if (*(s16 *)(var_a2 + 0x156) >= 0 && temp_s1 < 0x5DC) {
            temp_a0 = (temp_diff + 0x1387) & 0xFFFF;
            if (temp_a0 < 0x1B57) {
                *(s32 *)(arg0 + 4) = 0x501;
                *(u8 **)(arg0 + 0x1B4) = var_a2;
                temp_flags = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(arg0 + 0x154) = temp_flags;
                if (temp_a0 < 0xBB7) {
                    *(u16 *)(arg0 + 0x154) = (temp_flags & 0x1FFF) | 0x8000;
                }
                if ((u32)((temp_diff + 0x1F3) & 0xFFFF) < 0x9C3) {
                    *(u16 *)(arg0 + 0x154) = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
