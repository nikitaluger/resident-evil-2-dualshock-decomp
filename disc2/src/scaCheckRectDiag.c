/* identical to func_8004D484 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Type 2 SCA handler: triangular half of a rectangle cut by its diagonal. Tests whether the position (with radius R) lies inside the diagonal half of the SCA entry's rectangle. */ s32 scaCheckRectDiag(void *pPos, s32 R, void *pT) {
    s32 twiceR;
    u16 rectW;
    u16 rectD;

    twiceR = R * 2;
    rectW = M2C_FIELD(pT, u16 *, 4);
    rectD = M2C_FIELD(pT, u16 *, 6);
    return ((s32) ((M2C_FIELD(pPos, s32 *, 0) - (M2C_FIELD(pT, s16 *, 0) + rectW + R)) * -(rectD + twiceR)) / (s32) -(rectW + twiceR)) < (M2C_FIELD(pPos, s32 *, 8) - (M2C_FIELD(pT, s16 *, 2) + rectD + R));
}
