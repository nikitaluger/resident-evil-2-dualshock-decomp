/* identical to func_8004DDE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Tests whether an object position (x at +0, z at +8) falls within an SCA area rectangle, applying a range offset; returns nonzero when the point is inside. */ s32 scaTestPointInArea(void *pPos, s32 range, void *pArea) {
    u16 areaWidth;

    areaWidth = M2C_FIELD(pArea, u16 *, 4);
    return (M2C_FIELD(pPos, s32 *, 8) - (M2C_FIELD(pArea, s16 *, 2) - range)) < ((s32) ((M2C_FIELD(pPos, s32 *, 0) - (M2C_FIELD(pArea, s16 *, 0) + areaWidth + range)) * (-(s32) M2C_FIELD(pArea, u16 *, 6) - range * 2)) / (s32) (areaWidth + range * 2));
}


