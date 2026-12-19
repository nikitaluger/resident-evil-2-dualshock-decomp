/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8004C8D8(void *, s32, void *);    /* extern */

s32 func_8004D020(void *arg0, s32 arg1, void *arg2) {
    u16 sp10;
    s32 sp18;
    s32 sp20;
    s16 temp_a0_2;
    s16 temp_v0;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_lo_4;
    s32 temp_lo_5;
    s32 temp_lo_6;
    s32 temp_s1;
    s32 temp_s4;
    s32 temp_s6;
    s32 temp_t5;
    s32 temp_t7;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_v1_6;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_fp;
    u16 temp_s5;
    u16 temp_v1;
    u16 temp_v1_2;

    temp_s5 = M2C_FIELD(arg2, u16 *, 6);
    sp10 = temp_s5;
    temp_v1 = M2C_FIELD(arg2, u16 *, 2);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x84);
    temp_a0 = (s16) temp_v1 - arg1;
    temp_v1_2 = M2C_FIELD(arg2, u16 *, 0);
    temp_t9 = (s16) (temp_s5 + temp_v1) - temp_a0;
    temp_fp = M2C_FIELD(arg2, u16 *, 4);
    temp_v1_3 = temp_fp + temp_v1_2;
    temp_t5 = (temp_v1_3 + arg1) - (s16) temp_v1_2;
    temp_lo = (s32) (temp_t9 * (temp_t7 - (s16) temp_v1_2)) / temp_t5;
    temp_t8 = M2C_FIELD(arg0, s32 *, 0x8C);
    temp_s6 = temp_t8 - temp_a0;
    if (temp_lo < temp_s6) {
        sp20 = MULT_HI((s16) temp_v1_2, 0x38E38E39);
        sp18 = MULT_HI(temp_v1_3, 0x38E38E39);
        temp_v1_4 = M2C_FIELD(arg2, u16 *, 0) / 18;
        temp_v0 = M2C_FIELD(arg2, u16 *, 2) / 18;
        sp20 = MULT_HI((s16) M2C_FIELD(arg0, u16 *, 0x118), 0x38E38E39);
        temp_a0_2 = (temp_s5 + temp_v1) / 18;
        temp_s4 = temp_a0_2 - temp_v0;
        temp_v1_5 = (temp_fp + temp_v1_2) / 18;
        temp_s1 = temp_v1_5 - temp_v1_4;
        if (((((temp_s4 * (s16) (M2C_FIELD(arg0, u16 *, 0x118) / 18)) - (temp_s1 * (s16) (M2C_FIELD(arg0, u16 *, 0x11A) / 18))) - (temp_v1_4 * temp_a0_2)) + (temp_v1_5 * temp_v0)) < 0) {
            if (((u32) (temp_t7 - ((s16) temp_v1_2 - arg1)) < (u32) (temp_fp + arg1)) && ((u32) (temp_t8 - (s16) temp_v1) < (u32) (sp10 + arg1))) {
                return func_8004C8D8(arg0, arg1, arg2);
            }
            goto block_12;
        }
        temp_a1 = temp_s6 - temp_lo;
        temp_lo_2 = (s32) (temp_t5 * temp_a1) / temp_t9;
        temp_lo_3 = temp_lo_2 * temp_lo_2;
        temp_v1_6 = temp_lo_3 + (temp_a1 * temp_a1);
        temp_lo_4 = (s32) (temp_lo_2 * temp_a1 * temp_a1) / temp_v1_6;
        temp_lo_5 = (s32) (temp_lo_3 * temp_a1) / temp_v1_6;
        var_v0 = temp_lo_4;
        if (temp_lo_4 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 < 0x191) {
            var_v0_2 = temp_lo_5;
            if (temp_lo_5 < 0) {
                var_v0_2 = -var_v0_2;
            }
            if (var_v0_2 < 0x191) {
                temp_a1_2 = ((M2C_FIELD(arg0, s32 *, 0x84) / 18) - temp_v1_4) * temp_s4;
                temp_lo_6 = ((M2C_FIELD(arg0, s32 *, 0x8C) / 18) - temp_v0) * temp_s1;
                M2C_FIELD(arg0, s32 *, 0x84) = (s32) (temp_t7 + temp_lo_4);
                M2C_FIELD(arg0, s32 *, 0x8C) = (s32) (M2C_FIELD(arg0, s32 *, 0x8C) - temp_lo_5);
                if ((temp_a1_2 - temp_lo_6) >= 0) {
block_12:
                    return 1;
                }
            }
            goto block_13;
        }
block_13:
        M2C_FIELD(arg0, s32 *, 0x84) = (s32) (s16) M2C_FIELD(arg0, u16 *, 0x118);
        M2C_FIELD(arg0, s32 *, 0x8C) = (s32) (s16) M2C_FIELD(arg0, u16 *, 0x11A);
        return 1;
    }
    return 0;
}
