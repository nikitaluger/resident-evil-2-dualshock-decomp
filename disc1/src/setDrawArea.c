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

s32 makeClipStart(s16, s16);                        /* extern */
s32 makeClipEnd(s16, s16);                        /* extern */

/**
 * Fills a DR_AREA GPU primitive for a rectangle: sets the tag's payload length
 * to 2, then stores the clip-start command for the rectangle's origin and the
 * clip-end command for its bottom-right corner (origin + extent - 1). The clip
 * builders clamp the coordinates to the screen and encode them for the GPU.
 * The primitive's link address is left untouched.
 */
void setDrawArea(DrawAreaPrim *area, ClipRect *rect) {
    area->tag.len = 2;
    area->clipStart = makeClipStart(rect->x, rect->y);
    area->clipEnd = makeClipEnd((s16) (((u16) rect->x + rect->w) - 1), (s16) (((u16) rect->y + rect->h) - 1));
}
