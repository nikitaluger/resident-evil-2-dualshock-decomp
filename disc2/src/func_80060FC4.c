/* identical to func_80060FEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800D7600;
extern u8 *D_800D7604;
extern u16 D_800DFA92;

void func_80060FC4(u8 *arg0) {
    s32 temp_t0;
    s32 temp_v1;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_v1_2;
    u32 temp_a0_2;
    u8 *a2;
    s32 diff;
    u16 dfada;

    a2 = D_800D7600;
    if (a2 != NULL) {
        diff = *(s32 *)(a2 + 0x3C) - *(s32 *)(arg0 + 0x3C);
        if ((*(s16 *)(a2 + 0x156) >= 0) && !(*(u16 *)(a2 + 0x10E) & 0x2000) && ((u32)((diff + 0x1387) & 0xFFFF) < 0x1B57U)) {
            *(s32 *)(arg0 + 4) = 0x501;
            *(u8 **)(arg0 + 0x1B4) = a2;
            temp_a0 = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x4000;
            *(u16 *)(arg0 + 0x154) = temp_a0;
            temp_v1 = *(s32 *)(a2 + 0x3C) - *(s32 *)(arg0 + 0x3C);
            if ((u32)((temp_v1 + 0x1387) & 0xFFFF) < 0xBB7U) {
                *(u16 *)(arg0 + 0x154) = (temp_a0 & 0x1FFF) | 0x8000;
            }
            var_v0 = temp_v1 + 0x1F3;
            goto block_15;
        }
    }
    a2 = D_800D7604;
    dfada = D_800DFA92;
    if (a2 != NULL) {
        temp_t0 = *(s32 *)(a2 + 0x3C) - *(s32 *)(arg0 + 0x3C);
        if ((*(s16 *)(a2 + 0x156) >= 0) && !(*(u16 *)(a2 + 0x10E) & 0x2000) && (dfada < 0x7D0U)) {
            temp_a0_2 = (temp_t0 + 0x1387) & 0xFFFF;
            if (temp_a0_2 < 0x1B57U) {
                *(s32 *)(arg0 + 4) = 0x501;
                *(u8 **)(arg0 + 0x1B4) = a2;
                temp_v1_2 = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(arg0 + 0x154) = temp_v1_2;
                if (temp_a0_2 < 0xBB7U) {
                    *(u16 *)(arg0 + 0x154) = (temp_v1_2 & 0x1FFF) | 0x8000;
                }
                var_v0 = temp_t0 + 0x1F3;
block_15:
                if ((u32)(var_v0 & 0xFFFF) < 0x9C3U) {
                    *(u16 *)(arg0 + 0x154) = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
