/* identical to func_80050110 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 func_800500E8(void *arg0, void *arg1) {
    s32 temp_lo;
    s32 var_a2;

    temp_lo = (s32) (M2C_FIELD(arg1, u16 *, 6) * (M2C_FIELD(arg0, s32 *, 0) - M2C_FIELD(arg1, s16 *, 0))) / (s32) M2C_FIELD(arg1, u16 *, 4);
    var_a2 = 0;
    if (temp_lo < (M2C_FIELD(arg0, s32 *, 8) - M2C_FIELD(arg1, s16 *, 2))) {
        var_a2 = 2;
        if (-temp_lo < (M2C_FIELD(arg0, s32 *, 8) - (M2C_FIELD(arg1, s16 *, 2) + M2C_FIELD(arg1, u16 *, 6)))) {
            var_a2 = 3;
        }
    } else if (-temp_lo > (M2C_FIELD(arg0, s32 *, 8) - (M2C_FIELD(arg1, s16 *, 2) + M2C_FIELD(arg1, u16 *, 6)))) {
        var_a2 = 1;
    }
    return var_a2;
}
