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

void *func_8008DBBC(void *arg0, void *arg1) {
    s32 temp_t0;
    s32 temp_t0_2;
    s32 temp_t0_3;
    s32 temp_t0_4;
    s32 temp_t3;
    s32 temp_t4;
    s32 temp_t5;

    temp_t0 = M2C_FIELD(arg0, s32 *, 0);
    temp_t3 = M2C_FIELD(arg1, s32 *, 0);
    temp_t4 = M2C_FIELD(arg1, s32 *, 4);
    temp_t5 = M2C_FIELD(arg1, s32 *, 8);
    temp_t0_2 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((((s32) ((s16) (temp_t0 & 0xFFFF) * temp_t3) >> 0xC) & 0xFFFF) | (((s32) ((temp_t0 >> 0x10) * temp_t4) >> 0xC) << 0x10));
    temp_t0_3 = M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((((s32) ((s16) (temp_t0_2 & 0xFFFF) * temp_t5) >> 0xC) & 0xFFFF) | (((s32) ((temp_t0_2 >> 0x10) * temp_t3) >> 0xC) << 0x10));
    temp_t0_4 = M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 8) = (s32) ((((s32) ((s16) (temp_t0_3 & 0xFFFF) * temp_t4) >> 0xC) & 0xFFFF) | (((s32) ((temp_t0_3 >> 0x10) * temp_t5) >> 0xC) << 0x10));
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) ((((s32) ((s16) (temp_t0_4 & 0xFFFF) * temp_t3) >> 0xC) & 0xFFFF) | (((s32) ((temp_t0_4 >> 0x10) * temp_t4) >> 0xC) << 0x10));
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) ((s32) ((s16) (M2C_FIELD(arg0, s32 *, 0x10) & 0xFFFF) * temp_t5) >> 0xC);
    return arg0;
}
