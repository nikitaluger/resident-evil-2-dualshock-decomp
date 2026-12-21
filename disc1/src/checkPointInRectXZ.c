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

/* Tests whether an (X, Z) point lies inside an axis-aligned XZ rectangle: returns 1 if point.x-z is within [rect.x, rect.x+rect.w] and point.z-rect.z within [rect.z, rect.z+rect.h], else 0. */ s32 checkPointInRectXZ(void *point, void *rect) {
    if (((u32) (M2C_FIELD(point, s32 *, 0) - M2C_FIELD(rect, s16 *, 0)) > (u32) M2C_FIELD(rect, s16 *, 4))
        || ((u32) (M2C_FIELD(point, s32 *, 8) - M2C_FIELD(rect, s16 *, 2)) > (u32) M2C_FIELD(rect, s16 *, 6))) {
        return 0;
    }
    return 1;
}
