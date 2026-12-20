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

/** Floor height at (posX, posZ) inside one SCA rectangle: interpolates linearly
 *  across the edge selected by Type bits 4-5, scaled by 0x708 (the maximum
 *  height), and clamps the result to 0..0x708. */
s32 scaGetFloorHeight(s32 posX, s32 posZ, s32 height, ScaData *pSca) {
    s32 offset;

    switch ((pSca->Type & 0x30) >> 4) {
    case 0:
        offset = (posX - (pSca->X + pSca->W)) * 0x708;
        height = -offset / pSca->W;
        break;
    case 1:
        offset = (pSca->X - posX) * 0x708;
        height = -offset / pSca->W;
        break;
    case 2:
        offset = (posZ - (pSca->Z + pSca->D)) * 0x708;
        height = -offset / pSca->D;
        break;
    case 3:
        offset = (pSca->Z - posZ) * 0x708;
        height = -offset / pSca->D;
        break;
    }
    if (height >= 0x709) {
        height = 0x708;
    }
    if (height < 0) {
        height = 0;
    }
    return height;
}
