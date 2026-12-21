/* identical to func_800569D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK espSetRoutineByIdType(u8, u8, u8, s32);             /* extern */
s32 getWorkMatrix(s8, s8);                          /* extern */

s32 func_800569AC(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x1C);
    espSetRoutineByIdType(M2C_FIELD(temp_s0, u8 *, 1), M2C_FIELD(temp_s0, u8 *, 2), M2C_FIELD(temp_s0, u8 *, 3), getWorkMatrix(M2C_FIELD(temp_s0, s8 *, 4), M2C_FIELD(temp_s0, s8 *, 5)));
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (void *) (temp_s0 + 6);
    return 1;
}
