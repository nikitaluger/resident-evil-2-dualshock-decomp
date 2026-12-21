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

u32 SquareRoot0(s32);                        /* extern */

/**
 * Returns true when the XZ-plane distance between two 3D points is below range: squares the x and z
 * differences, takes the square root of their sum and compares it with range.
 */
s32 isWithinXZDistance(void *p0, void *p1, u32 range) {
    s32 dxSq;
    s32 dz;
    s32 dx;

    dx = M2C_FIELD(p0, s32 *, 0) - M2C_FIELD(p1, s32 *, 0);
    dxSq = dx * dx;
    dz = M2C_FIELD(p0, s32 *, 8) - M2C_FIELD(p1, s32 *, 8);
    return SquareRoot0(dxSq + (dz * dz)) < range;
}
