/* adapted from similar verified C in runPlayerWeaponMotionStateHandler in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
/* draft from the matched look-alike runPlayerMotionStateHandler (100% similar), tried by autopilot */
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

extern M2C_UNK gEnemyIdleHandlerTable;

/**
 * Dispatches to the enemy idle handler selected by the command byte at work+5 from
 * gEnemyIdleHandlerTable, the slice of the shared enemy handler array that follows the motion and
 * action tables. Its only entry is an empty stub, so the idle state does nothing.
 */
void runEnemyIdleStateHandler(void *work) {
    ((void (*)()) *((M2C_UNK *)((s8 *)&gEnemyIdleHandlerTable + (M2C_FIELD(work, u8 *, 5) * 4))))();
}
