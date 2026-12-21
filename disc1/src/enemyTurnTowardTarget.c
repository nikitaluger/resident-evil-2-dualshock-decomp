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
M2C_UNK setEnemyTarget(void *);                      /* extern */

/**
 * Enemy AI substate: acquires a target, turns toward it for a limited time, and advances to the next
 * state when aligned or when the timer expires.
 */
void enemyTurnTowardTarget(void *enemy) {
    u8 timer;
    s32 turnDir;
    void *target;

    switch (M2C_FIELD(enemy, u8 *, 7)) {
    case 0:
        M2C_FIELD(enemy, u8 *, 7) = 1;
        setEnemyTarget(enemy);
        target = M2C_FIELD(enemy, void **, 0x1B4);
        if (target == enemy) goto end_state;
        M2C_FIELD(enemy, s32 *, 0x14C) = 0xF0309;
        M2C_FIELD(enemy, u8 *, 0x16B) = 12;
    case 1:
        target = M2C_FIELD(enemy, void **, 0x1B4);
        if (target != enemy) turnTowardPoint(enemy, M2C_FIELD(target, s32 *, 0x38), M2C_FIELD(target, s32 *, 0x40), 0xD8);
        turnDir = getTurnDirection(enemy, M2C_FIELD(target, s32 *, 0x38), M2C_FIELD(target, s32 *, 0x40), 0x10);
        if (turnDir == 0) M2C_FIELD(enemy, s16 *, 6) = 1;
        timer = M2C_FIELD(enemy, u8 *, 0x16B);
        M2C_FIELD(enemy, u8 *, 0x16B) = timer - 1;
        if (timer != 0) return;
    end_state:
        M2C_FIELD(enemy, s16 *, 6) = 1;
    default:
        return;
    }
}
