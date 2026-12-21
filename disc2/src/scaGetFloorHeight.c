/* identical to func_8004F8B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Computes the floor height at a position inside a collision area (ScaArea): the area's type bits
 * select which edge the floor slopes from, and the height is interpolated along the area's width or
 * depth, clamped to 0..1800. Used by the collision resolution code.
 */
s32 scaGetFloorHeight(s32 posX, s32 posZ, s32 height, s8 *pArea) {
    s32 delta;

    switch (((u16)M2C_FIELD(pArea, u16 *, 0xA) & 0x30) >> 4) {
    case 0:
        delta = (posX - (M2C_FIELD(pArea, s16 *, 0) + M2C_FIELD(pArea, u16 *, 4))) * 0x708;
        height = -delta / M2C_FIELD(pArea, u16 *, 4);
        break;
    case 1:
        delta = (M2C_FIELD(pArea, s16 *, 0) - posX) * 0x708;
        height = -delta / M2C_FIELD(pArea, u16 *, 4);
        break;
    case 2:
        delta = (posZ - (M2C_FIELD(pArea, s16 *, 2) + M2C_FIELD(pArea, u16 *, 6))) * 0x708;
        height = -delta / M2C_FIELD(pArea, u16 *, 6);
        break;
    case 3:
        delta = (M2C_FIELD(pArea, s16 *, 2) - posZ) * 0x708;
        height = -delta / M2C_FIELD(pArea, u16 *, 6);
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
