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

M2C_UNK turnTowardPoint(void *, s32, s32, M2C_UNK);   /* extern */
s32 getTurnDirection(void *, s32, s32, M2C_UNK);       /* extern */

/**
 * Enemy AI substate: on first entry starts the turn motion (move 9), then steers the enemy toward its
 * target entity's position and signals the next routine once it faces the target.
 */
void enemyAiTurnToTarget(void *pEm) {
    u8 routine3;
    void *pTarget;

    routine3 = M2C_FIELD(pEm, u8 *, 7);
    if (routine3 != 0) {
        if (routine3 != 1) {
            return;
        }
        goto block_4;
    }
    M2C_FIELD(pEm, u8 *, 7) = 1U;
    M2C_FIELD(pEm, s32 *, 0x14C) = 0xF0309;
block_4:
    pTarget = M2C_FIELD(pEm, M2C_UNK **, 0x1B4);
    turnTowardPoint(pEm, M2C_FIELD(pTarget, s32 *, 0x38), M2C_FIELD(pTarget, s32 *, 0x40), 0xD8);
    if (getTurnDirection(pEm, M2C_FIELD(pTarget, s32 *, 0x38), M2C_FIELD(pTarget, s32 *, 0x40), 0x10) == 0) {
        M2C_FIELD(pEm, s16 *, 6) = 1;
    }
}
