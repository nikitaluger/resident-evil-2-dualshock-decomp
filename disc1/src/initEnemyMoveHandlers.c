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

extern M2C_UNK *gEnemyMoveHandlers[];
extern M2C_UNK updateEnemyMove;

/**
 * Resets the 28-entry enemy move handler table at 0x800CFF5C so every entry
 * points at the default handler updateEnemyMove. Called when a game starts;
 * enemy code later replaces individual entries with per-enemy routines.
 */
void initEnemyMoveHandlers(void) {
    gEnemyMoveHandlers[0] = &updateEnemyMove;
    gEnemyMoveHandlers[1] = &updateEnemyMove;
    gEnemyMoveHandlers[2] = &updateEnemyMove;
    gEnemyMoveHandlers[3] = &updateEnemyMove;
    gEnemyMoveHandlers[4] = &updateEnemyMove;
    gEnemyMoveHandlers[5] = &updateEnemyMove;
    gEnemyMoveHandlers[6] = &updateEnemyMove;
    gEnemyMoveHandlers[7] = &updateEnemyMove;
    gEnemyMoveHandlers[8] = &updateEnemyMove;
    gEnemyMoveHandlers[9] = &updateEnemyMove;
    gEnemyMoveHandlers[10] = &updateEnemyMove;
    gEnemyMoveHandlers[11] = &updateEnemyMove;
    gEnemyMoveHandlers[12] = &updateEnemyMove;
    gEnemyMoveHandlers[13] = &updateEnemyMove;
    gEnemyMoveHandlers[14] = &updateEnemyMove;
    gEnemyMoveHandlers[15] = &updateEnemyMove;
    gEnemyMoveHandlers[16] = &updateEnemyMove;
    gEnemyMoveHandlers[17] = &updateEnemyMove;
    gEnemyMoveHandlers[18] = &updateEnemyMove;
    gEnemyMoveHandlers[19] = &updateEnemyMove;
    gEnemyMoveHandlers[20] = &updateEnemyMove;
    gEnemyMoveHandlers[21] = &updateEnemyMove;
    gEnemyMoveHandlers[22] = &updateEnemyMove;
    gEnemyMoveHandlers[23] = &updateEnemyMove;
    gEnemyMoveHandlers[24] = &updateEnemyMove;
    gEnemyMoveHandlers[25] = &updateEnemyMove;
    gEnemyMoveHandlers[26] = &updateEnemyMove;
    gEnemyMoveHandlers[27] = &updateEnemyMove;
}
