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
extern u16 gTmpScdW;
extern u8 gTmpScdD[];

/**
 * Resolves an actor's collision against one SCA rectangle on the Z axis for a Z-aligned capsule, whose
 * radius is half the rectangle's width. If the actor's Z lies between the capsule's two cap centres it
 * hands the rectangle to scaResolveRectAxisCollision; above or below them it rebuilds the far or near
 * end cap as a circle in the shared Tmp_Scd scratch and pushes the actor out of it with
 * scaCalcCirclePushOut.
 */
void scaCheckCapsuleZ(s8 *pPos, s32 R, s8 *pT_xz) {
    u32 zSide;

    zSide = ((u32)(M2C_FIELD(pPos, s32 *, 0x8C) - (s16)(M2C_FIELD(pT_xz, u16 *, 6) + M2C_FIELD(pT_xz, u16 *, 2) - (M2C_FIELD(pT_xz, u16 *, 4) >> 1))) >> 30) & 2;
    zSide |= (u32)(M2C_FIELD(pPos, s32 *, 0x8C) - (s16)(M2C_FIELD(pT_xz, u16 *, 2) + (M2C_FIELD(pT_xz, u16 *, 4) >> 1))) >> 31;

    switch (zSide) {
    case 0:
        *(u16 *)(gTmpScdD + 0) = M2C_FIELD(pT_xz, u16 *, 4);
        gTmpScdZ = M2C_FIELD(pT_xz, u16 *, 6) + M2C_FIELD(pT_xz, u16 *, 2) - M2C_FIELD(pT_xz, u16 *, 4);
        gTmpScdW = M2C_FIELD(pT_xz, u16 *, 4);
        *(u16 *)(gTmpScdD - 6) = M2C_FIELD(pT_xz, u16 *, 0);
        scaCalcCirclePushOut(pPos, R, gTmpScdD - 6);
        return;
    case 2:
        scaResolveRectAxisCollision(pPos, R, pT_xz);
        return;
    case 3:
        *(u16 *)(gTmpScdD + 0) = M2C_FIELD(pT_xz, u16 *, 4);
        gTmpScdZ = M2C_FIELD(pT_xz, u16 *, 2);
        gTmpScdW = M2C_FIELD(pT_xz, u16 *, 4);
        *(u16 *)(gTmpScdD - 6) = M2C_FIELD(pT_xz, u16 *, 0);
        scaCalcCirclePushOut(pPos, R, gTmpScdD - 6);
        return;
    }
}
