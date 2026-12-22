/* identical to func_8002C904 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Returns 1 when a point's X/Z position lies within an axis-aligned XZ box's origin and width/depth
 * bounds.
 */
s32 checkPointInBox(void *point, void *box) {
    if (((u32) (M2C_FIELD(point, s32 *, 0) - M2C_FIELD(box, s16 *, 0)) > (u32) M2C_FIELD(box, u16 *, 4))
        || ((u32) (M2C_FIELD(point, s32 *, 8) - M2C_FIELD(box, s16 *, 2)) > (u32) M2C_FIELD(box, u16 *, 6))) {
        return 0;
    }
    return 1;
}
