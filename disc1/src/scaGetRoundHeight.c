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

s32 SquareRoot0();

/**
 * Computes the floor height of a round SCA entry (Id type 13) at the player's Z position: the entry's
 * half depth is the radius of a circle centred on the entry's Z middle, so the surface peaks at lowY
 * and drops by the radius at the edges. highY is unused.
 */
s32 scaGetRoundHeight(void *pPos, s32 lowY, s32 highY, void *pT) {
    s32 radiusSq;
    s32 dz;
    u32 radius;

    radius = (u16) M2C_FIELD(pT, u16 *, 6) >> 1;
    radiusSq = radius * radius;
    dz = (M2C_FIELD(pT, s16 *, 2) + radius) - M2C_FIELD(pPos, s32 *, 8);
    return (lowY - radius) + SquareRoot0(radiusSq - (dz * dz), radiusSq);
}
