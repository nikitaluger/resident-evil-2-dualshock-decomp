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

void enemyAiUpdateTurnMode(void *arg0, u32 arg1, u32 arg2);
void enemyAiSelectAction(void *arg0, u32 arg1, u32 arg2);

/* Partial ENEMY_WORK view used by the AI dispatcher. */
typedef struct {
    u8 pad0[8];
    u8 id;            /* 0x08: enemy type id */
    u8 pad9[0xE - 9];
    u16 atEmFlg;      /* 0x0E: bit 0x8000 enables the hit-flash counter */
    u8 pad10[0x223 - 0x10];
    u8 flashCounter;  /* 0x223: hit-flash phase, bit 0x80 = bright half */
    u8 pad224[0x22A - 0x224];
    u8 coolDown;      /* 0x22A: countdown byte */
} EnemyAiState;

/**
 * Per-frame enemy AI entry: while the hit flag is set it advances the flash phase counter
 * (wrapping at 0x80, high bit set after 0x3C), otherwise clears it; ticks the cooldown byte;
 * then runs the action AI for enemy ids 0x45/0x4F or the turn-mode AI for everything else.
 */
void enemyAiDispatch(EnemyAiState *pEm, u32 kan, u32 seq) {
    u32 blink;
    u8 cool;

    if (pEm->atEmFlg & 0x8000) {
        blink = (u8)((pEm->flashCounter + 1) & 0x7F);
        pEm->flashCounter = blink;
        if (0x3C < blink) {
            pEm->flashCounter = blink | 0x80;
        }
    } else {
        pEm->flashCounter = 0;
    }
    cool = (s8)pEm->coolDown;
    if (cool != 0) {
        pEm->coolDown = (u8)(cool - 1);
    }
    if ((pEm->id == 0x45) || (pEm->id == 0x4F)) {
        enemyAiSelectAction(pEm, kan, seq);
    } else {
        enemyAiUpdateTurnMode(pEm, kan, seq);
    }
}
