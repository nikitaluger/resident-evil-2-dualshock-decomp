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

u32 scaCalcRectAxisPushOut(ScaCollisionWork *pEm, s32 zRadius, ScaData *pScd);

/**
 * Resolves an actor's collision box against one SCA rectangle on the X/Z axes.
 * It measures the gap and the combined span on each axis; if the box is inside
 * on both axes it hands the push-out to scaCalcRectAxisPushOut. Otherwise it
 * pushes the actor's X and/or Z position to the near rectangle edge, choosing
 * the side from the sign of the previous displacement, and returns 1.
 */
u32 scaResolveRectAxisCollision(ScaCollisionWork *pEm, s32 zRadius, ScaData *pScd) {
    register s32 gapX;
    register s32 gapZ;
    register u32 side;
    register s32 spanX;
    register s32 spanZ;
    register s32 pos;
    register s32 delta;

    gapX = pEm->unk_118 + pEm->unk_90 - pScd->X;
    gapZ = pEm->unk_11A + pEm->unk_92 - pScd->Z;
    spanX = pEm->unk_90 * 2 + pScd->W;
    spanZ = pEm->unk_92 * 2 + pScd->D;

    side = ((u32)gapX >= spanX) << 1;
    side |= (u32)gapZ >= spanZ;

    if (gapX == -1 || gapX == spanX + 1) {
        side = 2;
    }

    if (gapZ == -1 || gapZ == pScd->D + pEm->unk_92 * 2 + 1) {
        side = 1;
    }

    if (side == 0) {
        return scaCalcRectAxisPushOut(pEm, zRadius, pScd);
    }

    if (side & 2) {
        delta = pEm->unk_84 - pEm->unk_118;
        spanX = pEm->unk_90 + (pScd->W >> 1) + 1;
        pos = pScd->X + (pScd->W >> 1);
        pEm->unk_84 = (delta >= 0) ? pos - spanX : pos + spanX;
    }
    if (side & 1) {
        delta = pEm->unk_8C - pEm->unk_11A;
        spanZ = pEm->unk_92 + (pScd->D >> 1) + 1;
        pos = pScd->Z + (pScd->D >> 1);
        pEm->unk_8C = (delta >= 0) ? pos - spanZ : pos + spanZ;
    }
    return 1;
}
