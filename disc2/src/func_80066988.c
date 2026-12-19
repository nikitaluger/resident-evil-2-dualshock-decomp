/* identical to func_800669B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8002959C(void *, s32, s32, s32);

void func_80066988(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a3_1;
    s32 sep_temp_a3_1;
    s32 temp_a3_2;
s32 __repair_phase_temp_a3;
    s32 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    if (temp_v1 != 1) {
        if ((temp_v1 < 2) && (temp_v1 == 0)) {
            *(u8 *)((s8 *)arg0 + 6) = 1U;
            *(s8 *)((s8 *)arg0 + 0x14E) = 7;
            if (*(u16 *)((s8 *)arg0 + 0x1CC) & 0x40) {
                *(s8 *)((s8 *)arg0 + 0x14E) = 0;
            }
            goto block_5;
        }
    } else {
block_5:
        __repair_phase_temp_a3 = ((*(u16 *)((s8 *)arg0 + 0x1CC) & 0x80) != 0) << 0x10;
        if (func_8002959C(arg0, arg1, arg2, __repair_phase_temp_a3 | 0x200) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2U;
            if (*(u16 *)((s8 *)arg0 + 0x1CC) & 4) {
                *(u8 *)((s8 *)arg0 + 6) = 1U;
            }
            *(u16 *)((s8 *)arg0 + 0x76) = (u16)(*(u16 *)((s8 *)arg0 + 0x76) + *(u16 *)((s8 *)arg0 + 0x1D6));
        } else {
            temp_a3_1 = *(u16 *)((s8 *)arg0 + 0x1CC);
            if (temp_a3_1 & 8) {
                sep_temp_a3_1 = 0x80 & temp_a3_1; temp_a3_1 = sep_temp_a3_1;
                temp_a3_2 = temp_a3_1 != 0;
                temp_a3_2 <<= 0x10;
                if (func_8002959C(arg0, arg1, arg2, temp_a3_2 | 0x200) != 0) {
                    *(u8 *)((s8 *)arg0 + 6) = 2U;
                    if (*(u16 *)((s8 *)arg0 + 0x1CC) & 4) {
                        *(u8 *)((s8 *)arg0 + 6) = 1U;
                    }
                    *(u16 *)((s8 *)arg0 + 0x76) = (u16)(*(u16 *)((s8 *)arg0 + 0x76) + *(u16 *)((s8 *)arg0 + 0x1D6));
                }
            }
            *(u16 *)((s8 *)arg0 + 0x76) = (u16)(*(u16 *)((s8 *)arg0 + 0x76) + *(u16 *)((s8 *)arg0 + 0x1D4));
        }
    }
}
