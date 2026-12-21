/* identical to calcNeckDir in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 atan12(s32 arg0);
s32 isqrt(s32 arg0);

/**
 * Computes the neck rotation (12-bit angle units, 0x1000 = full turn) that makes a neck at pBasePos
 * look toward pTargetPos: the yaw comes from the horizontal offset and the pitch from the vertical
 * offset over the horizontal distance. Writes yaw to pNeckRot->vy and pitch to pNeckRot->vz. baseYaw
 * is accepted for the parts API but not used here.
 */
u32 calcNeckDir(s8 *pBasePos, s8 *pTargetPos, s8 *pNeckRot, s16 baseYaw) {
    s32 dist;
    s32 angY;
    u32 angZ;
    u32 deltaZ;
    u32 deltaY;
    u32 side;
    s32 deltaX;

    deltaX = M2C_FIELD(pTargetPos, s32 *, 0) - M2C_FIELD(pBasePos, s32 *, 0);
    deltaZ = M2C_FIELD(pTargetPos, s32 *, 8) - M2C_FIELD(pBasePos, s32 *, 8);
    deltaY = M2C_FIELD(pBasePos, s32 *, 4) - M2C_FIELD(pTargetPos, s32 *, 4);
    dist = isqrt(deltaX * deltaX + deltaZ * deltaZ);
    if (deltaZ != 0) {
        if ((deltaZ & 0x80000000) != 0) {
            side = 0;
        } else {
            side = 1;
        }
        M2C_FIELD(pNeckRot, s16 *, 2) = (s16)(side * 0x800 + 0x400);
    }
    if (deltaX != 0) {
        angY = (s32)(deltaZ * 0x1000) / deltaX;
        angY = atan12(angY);
        angY = 0x1000 - angY;
        angY -= (u16)((u32)deltaX >> 0x14) & 0x800;
        angY &= 0xFFF;
        M2C_FIELD(pNeckRot, s16 *, 2) = (s16)angY;
    }
    if (deltaY != 0) {
        if ((deltaY & 0x80000000) != 0) {
            side = 0;
        } else {
            side = 1;
        }
        angZ = side * 0x800 + 0xC00;
        M2C_FIELD(pNeckRot, s16 *, 4) = (s16)angZ;
    }
    if (dist != 0) {
        angZ = (s32)(deltaY * 0x1000) / dist;
        angZ = atan12(angZ);
        M2C_FIELD(pNeckRot, s16 *, 4) = (s16)((0x1000 - angZ) & 0xFFF);
    }
}
