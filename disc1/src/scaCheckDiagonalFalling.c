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

/**
 * Tests the XZ point pPos (radius R) against the falling diagonal of the SCA
 * rectangle pT_xz expanded by R: the line from (X - R, Z + D + R) to
 * (X + W + R, Z - R). Returns nonzero when the point is on the inner side of
 * that diagonal; it is the per-shape collision handler for Id type 4.
 */
s32 scaCheckDiagonalFalling(HitPointXz *pPos, s32 R, ScaData *pT_xz) {
    u16 W;

    W = pT_xz->W;
    return (pPos->vz - (pT_xz->Z - R)) < ((pPos->vx - (pT_xz->X + W + R)) * (-(s32)pT_xz->D - R * 2)) / (s32)(W + R * 2);
}
