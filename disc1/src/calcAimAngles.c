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

s32 atanFixed(s32 arg0);
s32 SquareRoot0(s32 arg0);

/**
 * Computes aim angles from position pFrom toward pTo and writes the yaw at pRot+2 and the pitch at
 * pRot+4, in 0x1000-units-per-turn. Yaw comes from the XZ direction via atanFixed, pitch from the
 * vertical delta over the XZ distance; Front_dir_y is unused.
 */
u32 calcAimAngles(s8 *pFrom, s8 *pTo, s8 *pRot, s16 Front_dir_y) {
    s32 dist;
    s32 angY;
    u32 angZ;
    u32 dz;
    u32 dy;
    u32 side;
    s32 dx;

    dx = M2C_FIELD(pTo, s32 *, 0) - M2C_FIELD(pFrom, s32 *, 0);
    dz = M2C_FIELD(pTo, s32 *, 8) - M2C_FIELD(pFrom, s32 *, 8);
    dy = M2C_FIELD(pFrom, s32 *, 4) - M2C_FIELD(pTo, s32 *, 4);
    dist = SquareRoot0(dx * dx + dz * dz);
    if (dz != 0) {
        if ((dz & 0x80000000) != 0) {
            side = 0;
        } else {
            side = 1;
        }
        M2C_FIELD(pRot, s16 *, 2) = (s16)(side * 0x800 + 0x400);
    }
    if (dx != 0) {
        angY = (s32)(dz * 0x1000) / dx;
        angY = atanFixed(angY);
        angY = 0x1000 - angY;
        angY -= (u16)((u32)dx >> 0x14) & 0x800;
        angY &= 0xFFF;
        M2C_FIELD(pRot, s16 *, 2) = (s16)angY;
    }
    if (dy != 0) {
        if ((dy & 0x80000000) != 0) {
            side = 0;
        } else {
            side = 1;
        }
        angZ = side * 0x800 + 0xC00;
        M2C_FIELD(pRot, s16 *, 4) = (s16)angZ;
    }
    if (dist != 0) {
        angZ = (s32)(dy * 0x1000) / dist;
        angZ = atanFixed(angZ);
        M2C_FIELD(pRot, s16 *, 4) = (s16)((0x1000 - angZ) & 0xFFF);
    }
}
