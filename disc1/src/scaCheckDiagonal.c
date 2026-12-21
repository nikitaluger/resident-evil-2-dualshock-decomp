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

/* Position vector (PSY-Q VECTOR layout): world X/Y/Z. */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec16;

/**
 * Diagonal SCA floor test (SCA entry Id 3). The point is taken relative to the
 * rectangle's near corner (X-R, Z-R); the W/D extents are expanded by 2R and the
 * point's Z offset is compared against the diagonal Z = X * (D+2R)/(W+2R).
 * Returns nonzero when the point lies on the lower side of that diagonal.
 */
s32 scaCheckDiagonal(Vec16 *pPos, s32 R, ScaData *pT_xz) {
    s32 Dx;
    s32 Slope;
    s32 Span;
    s32 Dz;
    s32 Quot;

    Dx = pPos->vx - (pT_xz->X - R);
    Slope = pT_xz->D + R * 2;
    Span = pT_xz->W + R * 2;
    Dz = pPos->vz - (pT_xz->Z - R);
    Quot = Dx * Slope / Span;
    return Dz < Quot;
}
