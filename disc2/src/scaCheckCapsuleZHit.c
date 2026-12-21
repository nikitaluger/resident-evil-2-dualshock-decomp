/* identical to func_8004F17C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

u32 scaCheckCircle(s32 *arg0, s32 arg1, u8 *arg2);
extern u16 g_scaHitCircleZ;
extern u16 g_scaHitCircleW;
extern u8 g_scaHitCircleD[];

/**
 * Checks the entity position against SCA shape 8, a capsule running along Z: the position is inside
 * the capsule when it lies between the two end-cap centres, and then the check reports a hit. Past
 * either end it clamps the shape to that end cap and returns the circle check for it.
 */
u32 scaCheckCapsuleZHit(s8 *pPos, s32 radius, s8 *pShape) {
    u32 zone;

    zone = ((u32)(M2C_FIELD(pPos, s32 *, 8) - (s16)(M2C_FIELD(pShape, s16 *, 6) + M2C_FIELD(pShape, s16 *, 2) - (M2C_FIELD(pShape, u16 *, 4) >> 1))) >> 30) & 2;
    zone |= (u32)(M2C_FIELD(pPos, s32 *, 8) - (s16)(M2C_FIELD(pShape, s16 *, 2) + (M2C_FIELD(pShape, u16 *, 4) >> 1))) >> 31;

    switch (zone) {
    case 0:
        *(u16 *)(g_scaHitCircleD + 0) = M2C_FIELD(pShape, u16 *, 4);
        g_scaHitCircleZ = (s16)(M2C_FIELD(pShape, s16 *, 6) + M2C_FIELD(pShape, s16 *, 2) - M2C_FIELD(pShape, s16 *, 4));
        g_scaHitCircleW = M2C_FIELD(pShape, u16 *, 4);
        *(u16 *)(g_scaHitCircleD - 6) = M2C_FIELD(pShape, u16 *, 0);
        return scaCheckCircle((s32 *)pPos, radius, g_scaHitCircleD - 6);
    case 2:
        return 1;
    case 3:
        *(u16 *)(g_scaHitCircleD + 0) = M2C_FIELD(pShape, u16 *, 4);
        g_scaHitCircleZ = M2C_FIELD(pShape, s16 *, 2);
        g_scaHitCircleW = M2C_FIELD(pShape, u16 *, 4);
        *(u16 *)(g_scaHitCircleD - 6) = (u16)M2C_FIELD(pShape, u16 *, 0);
        return scaCheckCircle((s32 *)pPos, radius, g_scaHitCircleD - 6);
    }
}
