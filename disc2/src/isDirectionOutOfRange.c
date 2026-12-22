/* identical to func_80015758 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s16 getDirectionAngle(s16, s16, s16, s16);              /* extern */

/**
 * Returns nonzero when the direction from fromPos (x at +0, z at +8) to toPos falls
 * outside the tolerance window around targetAngle (12-bit wrap), i.e. the wrapped
 * angle difference is at or beyond tolerance on either side.
 */
s32 isDirectionOutOfRange(void *fromPos, void *toPos, s16 targetAngle, s16 tolerance) {
    return (u32) (((getDirectionAngle(M2C_FIELD(fromPos, s16 *, 0), M2C_FIELD(fromPos, s16 *, 8), M2C_FIELD(toPos, s16 *, 0), M2C_FIELD(toPos, s16 *, 8)) - targetAngle) + tolerance) & 0xFFF) >= (u32) (tolerance * 2);
}
