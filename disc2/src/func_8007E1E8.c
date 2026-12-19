/* identical to func_8007E230 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

s32 func_8007E7D0();
s32 func_80084694();
extern char D_800EA208[];

void func_8007E1E8(s16 arg0, s16 arg1) {
    s32 *temp_a3;
    s32 temp_a2;
    s32 var_v1;
    s32 temp_v0;
    s32 temp_v1;
    void *temp_s0;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;

    temp_v0 = (s32) (arg0 << 0x10);
    temp_v1 = (s32 *) D_800EA208;
    temp_a3 = (s32 *) ((s8 *) temp_v1 + (temp_v0 >> 0xE));
    temp_a2 = arg1 * 0xB0;
    temp_s0 = *temp_a3 + temp_a2;
    temp_v0 = M2C_FIELD(temp_s0, u8 *, 0x21);
    temp_v1 = M2C_FIELD(temp_s0, u8 *, 0x20);
    temp_v0 = temp_v0 + 1;
    M2C_FIELD(temp_s0, u8 *, 0x21) = temp_v0;
    if (temp_v1 == 0) {
        M2C_FIELD(temp_s0, s32 *, 0x88) = 0;
        M2C_FIELD(temp_s0, s8 *, 0x1C) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x90) = 0;
        if (M2C_FIELD((temp_a2 + *temp_a3), s32 *, 0x98) & 0x400) {
            M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 0xC);
            return;
        }
        M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 4);
        return;
    }
    if ((u32) (temp_v0 & 0xFF) < (u32) temp_v1) {
        M2C_FIELD(temp_s0, s32 *, 0x88) = 0;
        M2C_FIELD(temp_s0, s8 *, 0x1C) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x90) = 0;
        if (M2C_FIELD((temp_a2 + *temp_a3), s32 *, 0x98) & 0x400) {
            M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 0xC);
            var_v1 = M2C_FIELD(temp_s0, s32 *, 0xC);
        } else {
            M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 4);
            var_v1 = M2C_FIELD(temp_s0, s32 *, 4);
        }
        M2C_FIELD(temp_s0, s32 *, 8) = var_v1;
        return;
    }
    temp_v1_2 = temp_a2 + *temp_a3;
    M2C_FIELD(temp_v1_2, s32 *, 0x98) &= ~1;
    temp_v1_3 = temp_a2 + *temp_a3;
    M2C_FIELD(temp_v1_3, s32 *, 0x98) &= ~8;
    temp_v1_4 = temp_a2 + *temp_a3;
    M2C_FIELD(temp_v1_4, s32 *, 0x98) &= ~2;
    temp_v1_5 = temp_a2 + *temp_a3;
    M2C_FIELD(temp_v1_5, s32 *, 0x98) |= 0x200;
    temp_v1_6 = temp_a2 + *temp_a3;
    M2C_FIELD(temp_v1_6, s32 *, 0x98) |= 4;
    M2C_FIELD(temp_s0, s8 *, 0x14) = 0;
    if (M2C_FIELD((temp_a2 + *temp_a3), s32 *, 0x98) & 0x400) {
        M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_s0, s32 *, 0xC);
    } else {
        M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_s0, s32 *, 4);
    }
    if (M2C_FIELD(temp_s0, u8 *, 0x22) != 0xFF) {
        M2C_FIELD(temp_s0, s8 *, 0x14) = 0;
        func_8007E7D0(M2C_FIELD(temp_s0, u8 *, 0x22), M2C_FIELD(temp_s0, u8 *, 0x23), temp_a2, temp_a3);
        func_80084694((s16) (arg0 | (arg1 << 8)));
    }
    func_80084694((s16) (arg0 | (arg1 << 8)));
    M2C_FIELD(temp_s0, s32 *, 0x90) = (s32) M2C_FIELD(temp_s0, s16 *, 0x54);
}
