/* identical to func_80079498 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800AB1D8;
extern volatile s32 D_800AB240;
extern volatile s32 D_800AB268;
extern volatile s32 D_800AB26C;
extern volatile s32 D_800AB6A0;
extern volatile u16 D_800D5B40[];
extern volatile u16 D_800D5B42;
extern volatile u16 D_800D5B44;
extern volatile u16 D_800D5B46;

void func_80079450(s32 arg0, s32 arg1) {
    s32 var_v0;
    u32 temp_a1;
    u16 temp_a2;
    u32 temp_t0;
    u16 temp_a3;
    volatile u16 *temp_v1;
    volatile u16 *temp_v0;
    s32 temp_a0;

    temp_a1 = arg1 & 0xFFFFFF;
    temp_a2 = temp_a1;
    temp_t0 = temp_a1 >> 16;
    temp_a3 = temp_t0;
    if (arg0 != 0) {
        if (arg0 == 1) {
            if (D_800AB6A0 & 1) {
                temp_v0 = &D_800D5B40[0];
                *temp_v0 = temp_a2;
                D_800D5B42 = temp_a3;
                D_800AB26C |= 1;
                D_800AB268 |= temp_a1;
                if (D_800D5B44 & temp_a1) {
                    D_800D5B44 &= ~temp_a1;
                }
                if (D_800D5B46 & temp_t0) {
                    D_800D5B46 &= ~temp_t0;
                }
            } else {
                var_v0 = D_800AB240 | temp_a1;
                *(volatile u16 *)((s8 *)D_800AB1D8 + 0x188) = temp_a2;
                *(volatile u16 *)((s8 *)D_800AB1D8 + 0x18A) = temp_a3;
                goto block_14;
            }
        }
    } else if (D_800AB6A0 & 1) {
        D_800D5B44 = temp_a2;
        D_800D5B46 = temp_a3;
        D_800AB26C |= 1;
        D_800AB268 &= ~temp_a1;
        temp_v1 = (u16 *)&D_800D5B40[0]; do { } while (0);
        if (*temp_v1 & temp_a1) {
            *temp_v1 &= ~temp_a1;
        }
        if (D_800D5B42 & temp_t0) {
            D_800D5B42 &= ~temp_t0;
        }
    } else {
        *(u16 *)((s8 *)D_800AB1D8 + 0x18C) = temp_a2;
        *(u16 *)((s8 *)D_800AB1D8 + 0x18E) = temp_a3;
        spu79498_final284(var_v0, temp_a1);
block_14:
        D_800AB240 = var_v0;
    }
}
