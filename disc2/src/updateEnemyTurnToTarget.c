/* identical to func_80062D2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Turns an enemy toward its target point each frame: starts the turn, aims at the target's
 * X/Z with step 0xD8, and sets the turn-done flag at offset 6 when the remaining angle is
 * within tolerance 0x10. */
void updateEnemyTurnToTarget(void *pEnemy) {
    u8 turnState;
    void *pTarget;

    turnState = M2C_FIELD(pEnemy, u8 *, 7);
    if (turnState != 0) {
        if (turnState != 1) {
            return;
        }
        goto block_4;
    }
    M2C_FIELD(pEnemy, u8 *, 7) = 1U;
    M2C_FIELD(pEnemy, s32 *, 0x14C) = 0xF0309;
block_4:
    pTarget = M2C_FIELD(pEnemy, M2C_UNK **, 0x1B4);
    turnTowardPoint(pEnemy, M2C_FIELD(pTarget, s32 *, 0x38), M2C_FIELD(pTarget, s32 *, 0x40), 0xD8);
    if (getTurnDirection(pEnemy, M2C_FIELD(pTarget, s32 *, 0x38), M2C_FIELD(pTarget, s32 *, 0x40), 0x10) == 0) {
        M2C_FIELD(pEnemy, s16 *, 6) = 1;
    }
}
