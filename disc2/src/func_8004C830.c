/* identical to func_8004C858 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8004CA40(void *, void *, s32, s32);    /* extern */

void func_8004C830(void *arg0, s32 arg1, void *arg2) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a3;
    s32 var_t1;
    u16 temp_a0;

    temp_v1 = M2C_FIELD(arg2, s16 *, 0);
    temp_a0 = M2C_FIELD(arg0, u16 *, 0x90);
    temp_a1 = M2C_FIELD(arg0, s32 *, 0x84);
    var_t1 = ((M2C_FIELD(arg2, u16 *, 4) + temp_v1 + temp_a0) - temp_a1) + 1;
    temp_v1_2 = ((temp_v1 - temp_a0) - temp_a1) - 1;
    if (-temp_v1_2 < var_t1) {
        var_t1 = temp_v1_2;
    }
    temp_v1_3 = M2C_FIELD(arg2, s16 *, 2);
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x8C);
    var_a3 = ((M2C_FIELD(arg2, u16 *, 6) + temp_v1_3 + arg1) - temp_a0_2) + 1;
    temp_v1_4 = ((temp_v1_3 - arg1) - temp_a0_2) - 1;
    if (-temp_v1_4 < var_a3) {
        var_a3 = temp_v1_4;
    }
    func_8004CA40(arg0, arg0 + 0x118, var_t1, var_a3);
}
