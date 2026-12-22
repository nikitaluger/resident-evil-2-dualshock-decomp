/* identical to func_800605AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void UpdateEnemyAiDispatch(void *arg0, u32 arg1, u32 arg2);
void updateEnemyAlternateAiDispatch(void *arg0, u32 arg1, u32 arg2);

/**
 * Updates an enemy's blink and cooldown timers, then dispatches to the normal or alternate AI
 * handler based on the enemy type.
 */
void updateEnemyBlinkAndDispatchAi(void *pEm, u32 kan, u32 seq) {
    u32 blinkTimer;
    u8 coolDown;

    if (M2C_FIELD(pEm, u16 *, 0xE) & 0x8000) {
        blinkTimer = (u8)((M2C_FIELD(pEm, u8 *, 0x223) + 1) & 0x7F);
        M2C_FIELD(pEm, u8 *, 0x223) = blinkTimer;
        if (0x3C < blinkTimer) {
            M2C_FIELD(pEm, u8 *, 0x223) = blinkTimer | 0x80;
        }
    } else {
        M2C_FIELD(pEm, u8 *, 0x223) = 0;
    }
    coolDown = (s8)M2C_FIELD(pEm, u8 *, 0x22A);
    if (coolDown != 0) {
        M2C_FIELD(pEm, u8 *, 0x22A) = (u8)(coolDown - 1);
    }
    if ((M2C_FIELD(pEm, u8 *, 8) == 0x45) || (M2C_FIELD(pEm, u8 *, 8) == 0x4F)) {
        updateEnemyAlternateAiDispatch(pEm, kan, seq);
    } else {
        UpdateEnemyAiDispatch(pEm, kan, seq);
    }
}
