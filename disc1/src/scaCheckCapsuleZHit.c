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
extern u16 gTmpScdZ;
extern u16 gTmpScdW;
extern u8 gTmpScdD[];

/**
 * SCA floor geometry handler for collision entry type 8: a Z-aligned capsule (stadium) inscribed in
 * the entry's rectangle. A point between the two end caps is a hit directly; otherwise it rebuilds the
 * near or far cap as a circle in the shared Tmp_Scd scratch SCA_DATA and delegates to scaCheckCircle.
 * Returns nonzero on a hit.
 */
u32 scaCheckCapsuleZHit(s8 *pPos, s32 R, s8 *pSca) {
    u32 ZSide;

    ZSide = ((u32)(M2C_FIELD(pPos, s32 *, 8) - (s16)(M2C_FIELD(pSca, s16 *, 6) + M2C_FIELD(pSca, s16 *, 2) - (M2C_FIELD(pSca, u16 *, 4) >> 1))) >> 30) & 2;
    ZSide |= (u32)(M2C_FIELD(pPos, s32 *, 8) - (s16)(M2C_FIELD(pSca, s16 *, 2) + (M2C_FIELD(pSca, u16 *, 4) >> 1))) >> 31;

    switch (ZSide) {
    case 0:
        *(u16 *)(gTmpScdD + 0) = M2C_FIELD(pSca, u16 *, 4);
        gTmpScdZ = (s16)(M2C_FIELD(pSca, s16 *, 6) + M2C_FIELD(pSca, s16 *, 2) - M2C_FIELD(pSca, s16 *, 4));
        gTmpScdW = M2C_FIELD(pSca, u16 *, 4);
        *(u16 *)(gTmpScdD - 6) = M2C_FIELD(pSca, u16 *, 0);
        return scaCheckCircle((s32 *)pPos, R, gTmpScdD - 6);
    case 2:
        return 1;
    case 3:
        *(u16 *)(gTmpScdD + 0) = M2C_FIELD(pSca, u16 *, 4);
        gTmpScdZ = M2C_FIELD(pSca, s16 *, 2);
        gTmpScdW = M2C_FIELD(pSca, u16 *, 4);
        *(u16 *)(gTmpScdD - 6) = (u16)M2C_FIELD(pSca, u16 *, 0);
        return scaCheckCircle((s32 *)pPos, R, gTmpScdD - 6);
    }
}
