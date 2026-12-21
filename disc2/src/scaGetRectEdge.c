/* identical to func_80050110 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Classifies which edge region of a rectangle a point falls into, returning 0 for right, 1 for top, 2
 * for left, or 3 for bottom/inside. Used by SCA collision clipping.
 */
s32 scaGetRectEdge(void *point, void *rect) {
    s32 slope;
    s32 side;

    slope = (s32) (M2C_FIELD(rect, u16 *, 6) * (M2C_FIELD(point, s32 *, 0) - M2C_FIELD(rect, s16 *, 0))) / (s32) M2C_FIELD(rect, u16 *, 4);
    side = 0;
    if (slope < (M2C_FIELD(point, s32 *, 8) - M2C_FIELD(rect, s16 *, 2))) {
        side = 2;
        if (-slope < (M2C_FIELD(point, s32 *, 8) - (M2C_FIELD(rect, s16 *, 2) + M2C_FIELD(rect, u16 *, 6)))) {
            side = 3;
        }
    } else if (-slope > (M2C_FIELD(point, s32 *, 8) - (M2C_FIELD(rect, s16 *, 2) + M2C_FIELD(rect, u16 *, 6)))) {
        side = 1;
    }
    return side;
}
