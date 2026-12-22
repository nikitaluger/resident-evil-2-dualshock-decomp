/* identical to checkPointInRectXZ in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched) */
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

/* Psy-Q VECTOR layout; this XZ test only reads x and z. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Vec3;

/**
 * Tests whether a point lies inside an XZ rectangle: the unsigned difference
 * from the rectangle's near corner must not exceed each extent. Returns 1
 * when inside, 0 when outside.
 */
s32 checkPointInRectXZ(Vec3 *pPos, RectXZ *pRect) {
    if ((u32) (pPos->x - pRect->x) > (u32) pRect->w
        || (u32) (pPos->z - pRect->z) > (u32) pRect->d) {
        return 0;
    }
    return 1;
}
