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
 * Updates a CC texture-animation frame by computing the source rectangle coordinates. Handles static
 * and advancing/reversing frame modes based on the work counters and base position.
 */
void updateCcTextureFrame(void *work, void *rect, u32 mode) {
    switch (mode) {
    case 0:
        M2C_FIELD(rect, s16 *, 0) = (s16)((M2C_FIELD(work, u8 *, 3) >> 2) << 5);
        M2C_FIELD(rect, s16 *, 2) = (s16)((M2C_FIELD(work, u8 *, 3) & 3) << 6);
        break;
    case 1:
        M2C_FIELD(rect, s16 *, 0) = M2C_FIELD(work, u16 *, 4) + (s16)((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) >> 2) * 0x20;
        M2C_FIELD(rect, s16 *, 2) = M2C_FIELD(work, u16 *, 6) + ((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) & 3) * 0x40;
        if ((u32)M2C_FIELD(work, u8 *, 1) != (u32)M2C_FIELD(work, u8 *, 3) * (u32)M2C_FIELD(work, u8 *, 2) - 1) {
            M2C_FIELD(work, u8 *, 1)++;
        }
        break;
    case 2:
        M2C_FIELD(rect, s16 *, 0) = M2C_FIELD(work, u16 *, 4) + (s16)((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) >> 2) * 0x20;
        M2C_FIELD(rect, s16 *, 2) = M2C_FIELD(work, u16 *, 6) + ((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) & 3) * 0x40;
        M2C_FIELD(work, u8 *, 1)++;
        if ((u32)M2C_FIELD(work, u8 *, 1) == (u32)M2C_FIELD(work, u8 *, 3) * (u32)M2C_FIELD(work, u8 *, 2)) {
            M2C_FIELD(work, u8 *, 1) = M2C_FIELD(work, u8 *, 2);
        }
        break;
    case 3:
        M2C_FIELD(rect, s16 *, 0) = M2C_FIELD(work, u16 *, 4) + (s16)((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) >> 2) * 0x20;
        M2C_FIELD(rect, s16 *, 2) = M2C_FIELD(work, u16 *, 6) + ((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) & 3) * 0x40;
        M2C_FIELD(work, u8 *, 1)++;
        if ((u32)M2C_FIELD(work, u8 *, 1) == (u32)M2C_FIELD(work, u8 *, 3) * (u32)M2C_FIELD(work, u8 *, 2)) {
            M2C_FIELD(work, u8 *, 1) -= M2C_FIELD(work, u8 *, 2);
            M2C_FIELD(work, u8 *, 0) = 0x44;
        }
        break;
    case 4:
        M2C_FIELD(work, u8 *, 1)--;
        M2C_FIELD(rect, s16 *, 0) = M2C_FIELD(work, u16 *, 4) + (s16)((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) >> 2) * 0x20;
        M2C_FIELD(rect, s16 *, 2) = M2C_FIELD(work, u16 *, 6) + ((M2C_FIELD(work, u8 *, 1) / M2C_FIELD(work, u8 *, 2)) & 3) * 0x40;
        if (M2C_FIELD(work, u8 *, 1) == M2C_FIELD(work, u8 *, 2)) {
            M2C_FIELD(work, u8 *, 1) += M2C_FIELD(work, u8 *, 2);
            M2C_FIELD(work, u8 *, 0) = 0x43;
        }
        break;
    }
}
