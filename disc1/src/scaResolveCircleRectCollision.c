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

s32 scaCalcCirclePushOut(void *arg0, s32 arg1, void *arg2);
u32 scaResolveRectAxisCollision(s8 *pEm, s32 R, s8 *pScd);
extern u16 gTmpScdZ;
extern u8 gTmpScdW[];
extern u16 gTmpScdD;

/**
 * Dispatches an actor's XZ collision against an SCA rectangle: it classifies the
 * actor's X position against the rectangle's inner span, then either resolves the
 * full rectangle collision or builds an end-cap circle from the rectangle's edge
 * and pushes the actor out of it.
 */
void scaResolveCircleRectCollision(s8 *pEm, s32 radius, s8 *pRect) {
    u32 zone;

    zone = ((u32)(M2C_FIELD(pEm, s32 *, 0x84) - (s16)(M2C_FIELD(pRect, u16 *, 4) + M2C_FIELD(pRect, u16 *, 0) - (M2C_FIELD(pRect, u16 *, 6) >> 1))) >> 30) & 2;
    zone |= (u32)(M2C_FIELD(pEm, s32 *, 0x84) - (s16)(M2C_FIELD(pRect, u16 *, 0) + (M2C_FIELD(pRect, u16 *, 6) >> 1))) >> 31;

    switch (zone) {
    case 0:
        *(u16 *)(gTmpScdW + 0) = M2C_FIELD(pRect, u16 *, 6);
        *(u16 *)(gTmpScdW - 4) = M2C_FIELD(pRect, u16 *, 4) + M2C_FIELD(pRect, u16 *, 0) - M2C_FIELD(pRect, u16 *, 6);
        gTmpScdD = M2C_FIELD(pRect, u16 *, 6);
        gTmpScdZ = M2C_FIELD(pRect, u16 *, 2);
        scaCalcCirclePushOut(pEm, radius, gTmpScdW - 4);
        return;
    case 2:
        scaResolveRectAxisCollision(pEm, radius, pRect);
        return;
    case 3:
        *(u16 *)(gTmpScdW + 0) = M2C_FIELD(pRect, u16 *, 6);
        *(u16 *)(gTmpScdW - 4) = M2C_FIELD(pRect, u16 *, 0);
        gTmpScdD = M2C_FIELD(pRect, u16 *, 6);
        gTmpScdZ = M2C_FIELD(pRect, u16 *, 2);
        scaCalcCirclePushOut(pEm, radius, gTmpScdW - 4);
        return;
    }
}
