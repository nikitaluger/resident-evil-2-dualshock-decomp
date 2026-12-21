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
extern s16 D_800CFD3C;

/**
 * One AI tick for an enemy that keeps its distance from the target: while the state flag at 0x06 is
 * clear it reloads a 0x3C-frame timer and counts it down, then selects the next routine from the
 * target distance - 0xB01 when close (< 0xC8), otherwise 0xD01 when the target is far, the timer has
 * run out, or the global D_800CFD3C is at least 0x65. When no switch is made it turns toward the
 * stored target point (0x1C4/0x1C6) with a -0x30 step.
 */
void enemyAiUpdateChase(void *pEnemy) {
    s16 timer;
    u16 dist;

    if (M2C_FIELD(pEnemy, u8 *, 6) == 0) {
        M2C_FIELD(pEnemy, s16 *, 0x158) = 0x3C;
    }
    timer = M2C_FIELD(pEnemy, s16 *, 0x158);
    if (timer != 0) {
        M2C_FIELD(pEnemy, s16 *, 0x158) = (s16) (timer - 1);
    }
    dist = M2C_FIELD(pEnemy, u16 *, 0x21E);
    if (dist < 0xC8U) {
        M2C_FIELD(pEnemy, s32 *, 4) = 0xB01;
        return;
    }
    if ((M2C_FIELD(pEnemy, s16 *, 0x158) < 0x1E) && (dist >= 0x3E9U)) {
        M2C_FIELD(pEnemy, s32 *, 4) = 0xD01;
        return;
    }
    if (((u16) M2C_FIELD(pEnemy, u16 *, 0x21E) >= 0x2BDU) && (D_800CFD3C >= 0x65)) {
        M2C_FIELD(pEnemy, s32 *, 4) = 0xD01;
    }
    if (M2C_FIELD(pEnemy, s16 *, 0x158) == 0) {
        M2C_FIELD(pEnemy, s32 *, 4) = 0xD01;
    }
    turnTowardPoint(pEnemy, M2C_FIELD(pEnemy, s16 *, 0x1C4), M2C_FIELD(pEnemy, s16 *, 0x1C6), -0x30);
}
