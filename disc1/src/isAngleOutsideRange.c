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
 * Returns non-zero when the 12-bit direction angle from `from` to `to` lies outside the +/-halfAngle
 * cone around baseAngle. Each point is read as an XZ pair (X at offset 0, Z at offset 8).
 */
s32 isAngleOutsideRange(void *from, void *to, s16 baseAngle, s16 halfAngle) {
    return (u32) (((getDirectionAngle(M2C_FIELD(from, s16 *, 0), M2C_FIELD(from, s16 *, 8), M2C_FIELD(to, s16 *, 0), M2C_FIELD(to, s16 *, 8)) - baseAngle) + halfAngle) & 0xFFF) >= (u32) (halfAngle * 2);
}
