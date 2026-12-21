/* identical to func_8004EDF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 scaPushOutCircle(void *arg0, s32 arg1, void *arg2);
u32 scaResolveRectAxisCollision(s8 *pEm, s32 R, s8 *pScd);
extern u16 g_scaHitCircleZ;
extern u8 g_scaHitCircleW[];
extern u16 g_scaHitCircleD;

/**
 * Resolves an entity against SCA shape 7, a capsule running along X. When the entity is inside the
 * capsule's axis span it hands off to the general rectangle resolver; when it is past either end it
 * clamps the shape to that end cap and pushes the entity out of the resulting circle.
 */
void scaResolveCapsuleX(s8 *pEm, s32 R, s8 *pShape) {
    u32 zone;

    zone = ((u32)(M2C_FIELD(pEm, s32 *, 0x84) - (s16)(M2C_FIELD(pShape, u16 *, 4) + M2C_FIELD(pShape, u16 *, 0) - (M2C_FIELD(pShape, u16 *, 6) >> 1))) >> 30) & 2;
    zone |= (u32)(M2C_FIELD(pEm, s32 *, 0x84) - (s16)(M2C_FIELD(pShape, u16 *, 0) + (M2C_FIELD(pShape, u16 *, 6) >> 1))) >> 31;

    switch (zone) {
    case 0:
        *(u16 *)(g_scaHitCircleW + 0) = M2C_FIELD(pShape, u16 *, 6);
        *(u16 *)(g_scaHitCircleW - 4) = M2C_FIELD(pShape, u16 *, 4) + M2C_FIELD(pShape, u16 *, 0) - M2C_FIELD(pShape, u16 *, 6);
        g_scaHitCircleD = M2C_FIELD(pShape, u16 *, 6);
        g_scaHitCircleZ = M2C_FIELD(pShape, u16 *, 2);
        scaPushOutCircle(pEm, R, g_scaHitCircleW - 4);
        return;
    case 2:
        scaResolveRectAxisCollision(pEm, R, pShape);
        return;
    case 3:
        *(u16 *)(g_scaHitCircleW + 0) = M2C_FIELD(pShape, u16 *, 6);
        *(u16 *)(g_scaHitCircleW - 4) = M2C_FIELD(pShape, u16 *, 0);
        g_scaHitCircleD = M2C_FIELD(pShape, u16 *, 6);
        g_scaHitCircleZ = M2C_FIELD(pShape, u16 *, 2);
        scaPushOutCircle(pEm, R, g_scaHitCircleW - 4);
        return;
    }
}
