/* identical to func_800563E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 getTurnDirection(s32, s16, s16, s16);              /* extern */

s32 func_800563C0(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, M2C_UNK **, 0x1C);
    M2C_FIELD(arg0, M2C_UNK **, 0x1C) = (void *) (temp_v1 + 8);
    return getTurnDirection(M2C_FIELD(arg0, s32 *, 0x154), M2C_FIELD(temp_v1, s16 *, 2), M2C_FIELD(temp_v1, s16 *, 4), M2C_FIELD(temp_v1, s16 *, 6)) == 0;
}
