/* identical to func_80045B38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Turns an enemy toward its current target. The first pass selects a target and starts the turn with a
 * 12-frame timer; each later pass rotates toward the target and marks the turn finished once it faces
 * the target or the timer expires.
 */
void enemyTurnToTarget(void *actor) {
    u8 timerOld;
    s32 dir;
    void *target;

    switch (M2C_FIELD(actor, u8 *, 7)) {
    case 0:
        M2C_FIELD(actor, u8 *, 7) = 1;
        setEnemyTarget(actor);
        target = M2C_FIELD(actor, void **, 0x1B4);
        if (target == actor) goto end_state;
        M2C_FIELD(actor, s32 *, 0x14C) = 0xF0309;
        M2C_FIELD(actor, u8 *, 0x16B) = 12;
    case 1:
        target = M2C_FIELD(actor, void **, 0x1B4);
        if (target != actor) turnTowardPoint(actor, M2C_FIELD(target, s32 *, 0x38), M2C_FIELD(target, s32 *, 0x40), 0xD8);
        dir = getTurnDirection(actor, M2C_FIELD(target, s32 *, 0x38), M2C_FIELD(target, s32 *, 0x40), 0x10);
        if (dir == 0) M2C_FIELD(actor, s16 *, 6) = 1;
        timerOld = M2C_FIELD(actor, u8 *, 0x16B);
        M2C_FIELD(actor, u8 *, 0x16B) = timerOld - 1;
        if (timerOld != 0) return;
    end_state:
        M2C_FIELD(actor, s16 *, 6) = 1;
    default:
        return;
    }
}
