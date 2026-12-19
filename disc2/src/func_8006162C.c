/* identical to func_80061654 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800D7600;
extern u16 D_800DFA90;

void func_8006162C(u8 *arg0) {
    s32 temp_t0;
    u16 temp_v1;
    u32 temp_a0;
    u16 temp_a3;

    temp_a3 = D_800DFA90;
    if (D_800D7600 != NULL) {
        temp_t0 = *(s32 *)((u8 *)D_800D7600 + 0x3C) - *(s32 *)(arg0 + 0x3C);
        if ((*(s16 *)((u8 *)D_800D7600 + 0x156) >= 0) && ((*(u16 *)((u8 *)D_800D7600 + 0x10E) & 0x2000) == 0) && (temp_a3 < 0x9C4)) {
            temp_a0 = (temp_t0 + 0x1387) & 0xFFFF;
            if (temp_a0 < 0x1B57U) {
                *(s32 *)(arg0 + 4) = 0x501;
                *(void **)(arg0 + 0x1B4) = D_800D7600;
                temp_v1 = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(arg0 + 0x154) = temp_v1;
                if (temp_a0 < 0xBB7U) {
                    *(u16 *)(arg0 + 0x154) = (temp_v1 & 0x1FFF) | 0x8000;
                }
                if ((u32)((temp_t0 + 0x1F3) & 0xFFFF) < 0x9C3U) {
                    *(u16 *)(arg0 + 0x154) = (*(u16 *)(arg0 + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
