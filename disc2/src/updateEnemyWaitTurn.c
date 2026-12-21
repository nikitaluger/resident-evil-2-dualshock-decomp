/* identical to func_80063ABC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 turnTowardPoint();
extern s16 D_800CFCF4;

/**
 * Updates an enemy wait-and-turn state: initializes and counts down a timer, switches to close or
 * chase actions based on distance thresholds, then turns toward the target point.
 */
void updateEnemyWaitTurn(void *actor) {
    s16 timer;
    u16 dist;

    if (M2C_FIELD(actor, u8 *, 6) == 0) {
        M2C_FIELD(actor, s16 *, 0x158) = 0x3C;
    }
    timer = M2C_FIELD(actor, s16 *, 0x158);
    if (timer != 0) {
        M2C_FIELD(actor, s16 *, 0x158) = (s16) (timer - 1);
    }
    dist = M2C_FIELD(actor, u16 *, 0x21E);
    if (dist < 0xC8U) {
        M2C_FIELD(actor, s32 *, 4) = 0xB01;
        return;
    }
    if ((M2C_FIELD(actor, s16 *, 0x158) < 0x1E) && (dist >= 0x3E9U)) {
        M2C_FIELD(actor, s32 *, 4) = 0xD01;
        return;
    }
    if (((u16) M2C_FIELD(actor, u16 *, 0x21E) >= 0x2BDU) && (D_800CFCF4 >= 0x65)) {
        M2C_FIELD(actor, s32 *, 4) = 0xD01;
    }
    if (M2C_FIELD(actor, s16 *, 0x158) == 0) {
        M2C_FIELD(actor, s32 *, 4) = 0xD01;
    }
    turnTowardPoint(actor, M2C_FIELD(actor, s16 *, 0x1C4), M2C_FIELD(actor, s16 *, 0x1C6), -0x30);
}
