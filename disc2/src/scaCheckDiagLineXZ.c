/* identical to func_8004D940 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Returns true when the point (with radius) lies below the diagonal side of a rotated collision rectangle: it interpolates the line's Z at the point's X with the rectangle's half-span and slope, then compares with the point's Z. */ s32 scaCheckDiagLineXZ(void *pPos, s32 radius, void *pData) {
    s32 dx;
    s32 slope;
    s32 span;
    s32 dz;
    s32 cross;

    dx = M2C_FIELD(pPos, s32 *, 0) - (M2C_FIELD(pData, s16 *, 0) - radius);
    slope = M2C_FIELD(pData, u16 *, 6) + radius * 2;
    span = M2C_FIELD(pData, u16 *, 4) + radius * 2;
    dz = M2C_FIELD(pPos, s32 *, 8) - (M2C_FIELD(pData, s16 *, 2) - radius);
    cross = dx * slope / span;
    return dz < cross;
}
