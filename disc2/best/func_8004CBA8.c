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

s32 func_8004C8D8(void *, s32, void *, s32);        /* extern */

int abs(int);
s32 func_8004CBA8(void *arg0, s32 arg1, void *arg2) {
    s16 temp_a2;
    s16 temp_v1_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2_2;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_lo_3;
    s32 temp_lo_4;
    s32 temp_lo_5;
    s32 temp_lo_6;
    s32 temp_lo_7;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s6;
    s32 temp_t7;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_t3;
    u16 temp_t9;
    u16 temp_v0;
    u16 temp_v0_2;

    temp_v1 = arg1 * 2;
    temp_t9 = M2C_FIELD(arg2, u16 *, 6);
    temp_v0 = M2C_FIELD(arg2, u16 *, 0);
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x84);
    temp_t3 = M2C_FIELD(arg2, u16 *, 4);
    temp_lo_2 = (s32) ((-temp_v1 - temp_t9) * (temp_s0 - ((s16) temp_v0 - arg1))) / (s32) (temp_t3 + temp_v1);
    temp_v0_2 = M2C_FIELD(arg2, u16 *, 2);
    temp_s1 = M2C_FIELD(arg0, s32 *, 0x8C);
    temp_s6 = temp_s1 - (temp_t9 + (s16) temp_v0_2);
    if (temp_lo_2 < temp_s6) {
        temp_a2 = M2C_FIELD(arg2, u16 *, 0) / 18;
        temp_t7 = (temp_t9 + (s16) temp_v0_2) / 18;
        temp_v1_2 = M2C_FIELD(arg2, u16 *, 2) / 18;
        temp_s3 = temp_v1_2 - temp_t7;
        temp_a0 = (temp_t3 + (s16) temp_v0) / 18;
        temp_s2 = temp_a0 - temp_a2;
        temp_lo = temp_s2 * (s16) (M2C_FIELD(arg0, u16 *, 0x11A) / 18);
        if (((((temp_s3 * (s16) (M2C_FIELD(arg0, u16 *, 0x118) / 18)) - temp_lo) - (temp_a2 * temp_v1_2)) + (temp_a0 * temp_t7)) < 0) {
            if (((u32) (temp_s0 - (s16) temp_v0) < (u32) (temp_t3 + arg1)) && ((u32) (temp_s1 - (s16) temp_v0_2) < (u32) (temp_t9 + arg1))) {
                return func_8004C8D8(arg0, arg1, arg2, temp_lo);
            }
            goto block_12;
        }
        temp_a1 = temp_s6 - temp_lo_2;
        temp_lo_3 = (s32) ((temp_t3 + arg1) * temp_a1) / (s32) (temp_t9 + arg1);
        temp_lo_4 = temp_lo_3 * temp_lo_3;
        temp_v1_3 = temp_lo_4 + (temp_a1 * temp_a1);
        temp_lo_5 = (s32) (temp_lo_3 * temp_a1 * temp_a1) / temp_v1_3;
        temp_lo_6 = (s32) (temp_lo_4 * temp_a1) / temp_v1_3;
        var_v0 = abs(temp_lo_5);
        if (var_v0 < 0x191) {
            var_v0_2 = abs(temp_lo_6);
            if (var_v0_2 < 0x191) {
                temp_a2_2 = ((M2C_FIELD(arg0, s32 *, 0x84) / 18) - temp_a2) * temp_s3;
                temp_lo_7 = ((M2C_FIELD(arg0, s32 *, 0x8C) / 18) - temp_t7) * temp_s2;
                M2C_FIELD(arg0, s32 *, 0x84) = (s32) (temp_s0 - temp_lo_5);
                M2C_FIELD(arg0, s32 *, 0x8C) = (s32) (M2C_FIELD(arg0, s32 *, 0x8C) - temp_lo_6);
                if ((temp_a2_2 - temp_lo_7) >= 0) {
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
