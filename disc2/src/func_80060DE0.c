/* identical to func_80060E08 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800D7600;
extern u8 *D_800D7604;
extern u16 D_800DFA92;

void func_80060DE0(u8 *arg0) {
    u16 temp_v1;
    u8 *var_a1;

    var_a1 = D_800D7600;
    if (arg0[0x22A] == 0) {
        if ((var_a1 != NULL) && (*(s16 *)(var_a1 + 0x156) >= 0)) {
            temp_v1 = *(u16 *)(var_a1 + 0x10E);
            if (temp_v1 & 0x2000) {
                if ((temp_v1 & 1) && (*(s32 *)var_a1 & 0x04000000)) {
                    *(s32 *)(arg0 + 4) = 0x501;
                    *(void **)(arg0 + 0x1B4) = var_a1;
                    *(u16 *)(arg0 + 0x154) = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x2000;
                }
                goto block_7;
            }
            goto block_11;
        }
block_7:
        var_a1 = D_800D7604;
        temp_v1 = D_800DFA92;
        if ((var_a1 != NULL) && (*(s16 *)(var_a1 + 0x156) >= 0) && ((*(u16 *)(var_a1 + 0x10E) & 0x2000) == 0) && (temp_v1 < 0xBB8)) {
block_11:
            *(s32 *)(arg0 + 4) = 0x501;
            *(void **)(arg0 + 0x1B4) = var_a1;
            *(u16 *)(arg0 + 0x154) = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x4000;
        }
    }
}
