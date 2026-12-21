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

M2C_UNK checkRect(M2C_UNK *, s32);              /* extern */
extern M2C_UNK clearImageName;
extern void *pGpuJumpTable;

/**
 * libgpu ClearImage: validates the target rectangle (checkRect, debug builds),
 * then submits a VRAM fill for it with colour (r, g, b) through the GPU jump
 * table entry at +8.
 */
void ClearImage(s32 rect, u8 r, u8 g, u8 b) {
    checkRect(&clearImageName, rect);
    M2C_FIELD(pGpuJumpTable, M2C_UNK (**)(s32, s32, M2C_UNK, s32), 8)(M2C_FIELD(pGpuJumpTable, s32 *, 0xC), rect, 8, (((b & 0xFF) << 0x10) | 0x80000000) | ((g & 0xFF) << 8) | (r & 0xFF));
}
