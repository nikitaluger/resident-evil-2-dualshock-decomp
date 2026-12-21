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

void func_80010778(void *arg0, void *arg1, s32 arg2) {
    s32 temp_t1;
    s32 temp_t2;
    s32 temp_t3;
    u32 temp_a2;
    void *var_a0;
    void *var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_a2 = var_a1 + arg2;
    __repair_rows: {
        temp_t1 = M2C_FIELD(var_a1, s32 *, 4);
        temp_t2 = M2C_FIELD(var_a1, s32 *, 8);
        temp_t3 = M2C_FIELD(var_a1, s32 *, 0xC);
        M2C_FIELD(var_a0, s32 *, 0) = (s32) M2C_FIELD(var_a1, s32 *, 0);
        { s32 old, add, sum; do { do { do { do { old = var_a1; } while (0); } while (0); } while (0); } while (0);add = 0x10;sum = old + add;do { do { var_a1 = sum; } while (0); } while (0); }
        M2C_FIELD(var_a0, s32 *, 4) = temp_t1;
        M2C_FIELD(var_a0, s32 *, 8) = temp_t2;
        M2C_FIELD(var_a0, s32 *, 0xC) = temp_t3;
        var_a0 += 0x10;
    }
if ((u32) var_a1 < temp_a2) goto __repair_rows;
}
