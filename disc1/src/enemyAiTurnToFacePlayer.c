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

s32 getTurnDirection(M2C_UNK *, s32, s32, M2C_UNK);    /* extern */
s32 angleRemaining(void *, s16, M2C_UNK);            /* extern */
extern M2C_UNK gPlayerWork;
extern s16 gPlayerFacingY;

/**
 * Turns an enemy toward the player's direction by stepping its facing angle, then advances its AI
 * routine once aligned or after a timeout.
 */
void enemyAiTurnToFacePlayer(void *enemy) {
    s32 turnDir;

    if (M2C_FIELD(enemy, u8 *, 6) == 0) {
        turnDir = getTurnDirection(&gPlayerWork, M2C_FIELD(enemy, s32 *, 0x38), M2C_FIELD(enemy, s32 *, 0x40), 1);
        M2C_FIELD(enemy, u16 *, 0x15A) = (u16) (turnDir * 0x60);
        if ((turnDir * 0x600000) == 0) {
            M2C_FIELD(enemy, u16 *, 0x15A) = 0x60U;
        }
        M2C_FIELD(enemy, s8 *, 0x16A) = 0;
    }
    if ((angleRemaining(enemy, gPlayerFacingY, 0x200) == 0) && (M2C_FIELD(enemy, s8 *, 0x16A) >= 6)) {
        M2C_FIELD(enemy, s32 *, 4) = 1;
    }
    if (M2C_FIELD(enemy, s8 *, 0x16A) >= 0x79) {
        M2C_FIELD(enemy, s32 *, 4) = 1;
    }
    M2C_FIELD(enemy, u16 *, 0x76) = (u16) (M2C_FIELD(enemy, u16 *, 0x76) + M2C_FIELD(enemy, u16 *, 0x15A));
}
