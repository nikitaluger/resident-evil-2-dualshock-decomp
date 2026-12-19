extern u8 *pNearEnemy0;
extern u8 *pNearEnemy1;
extern u16 D_800DFADA;

void func_80060FEC(u8 *arg0) {
    s32 temp_t0;
    s32 temp_v1;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_v1_2;
    u32 temp_a0_2;
    u8 *a2;
    s32 diff;
    u16 dfada;

    a2 = pNearEnemy0;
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
    a2 = pNearEnemy1;
    dfada = D_800DFADA;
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
