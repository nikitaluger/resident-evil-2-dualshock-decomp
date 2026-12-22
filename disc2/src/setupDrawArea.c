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

s32 makeDrawAreaTopLeft(s16, s16);
s32 makeDrawAreaBottomRight(s16, s16);

/**
 * Sets up a draw-area primitive: code byte 2 at +3, packed top-left corner at +4,
 * packed bottom-right corner at +8, from a source rectangle (x0, y0, w, h).
 */
void setupDrawArea(void *prim, void *rect) {
    M2C_FIELD(prim, s8 *, 3) = 2;
    M2C_FIELD(prim, s32 *, 4) = makeDrawAreaTopLeft(M2C_FIELD(rect, s16 *, 0), M2C_FIELD(rect, s16 *, 2));
    M2C_FIELD(prim, s32 *, 8) = makeDrawAreaBottomRight((s16) (((u16) M2C_FIELD(rect, s16 *, 0) + M2C_FIELD(rect, u16 *, 4)) - 1), (s16) (((u16) M2C_FIELD(rect, s16 *, 2) + M2C_FIELD(rect, u16 *, 6)) - 1));
}
