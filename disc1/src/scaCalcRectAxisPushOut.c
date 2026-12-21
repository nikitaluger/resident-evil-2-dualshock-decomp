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

M2C_UNK scaApplyRectAxisPush(void *, void *, s32, s32);    /* extern */

/**
 * Pushes an actor's collision box out of one SCA rectangle on the X and Z axes.
 * For each axis it compares the two overlap depths (the actor center vs the
 * rectangle's near and far sides, with a one-unit margin) and keeps the signed
 * value for the nearer side, then hands both to scaApplyRectAxisPush, which
 * moves the actor and resolves cases where both axes are blocked.
 * Called by scaResolveRectAxisCollision when the box overlaps on both axes.
 */
void scaCalcRectAxisPushOut(ScaCollisionWork *pEm, s32 zRadius, ScaRect *pRect) {
    s16 rectX;
    s16 rectZ;
    s32 pushX;
    s32 pushZ;
    s32 leftX;
    s32 leftZ;

    rectX = pRect->unk_00;
    pushX = pRect->unk_04 + rectX + pEm->unk_90 - pEm->unk_84 + 1;
    leftX = rectX - pEm->unk_90 - pEm->unk_84 - 1;
    if (-leftX < pushX) {
        pushX = leftX;
    }
    rectZ = pRect->unk_02;
    pushZ = pRect->unk_06 + rectZ + zRadius - pEm->unk_8C + 1;
    leftZ = rectZ - zRadius - pEm->unk_8C - 1;
    if (-leftZ < pushZ) {
        pushZ = leftZ;
    }
    scaApplyRectAxisPush(pEm, &pEm->unk_118, pushX, pushZ);
}
