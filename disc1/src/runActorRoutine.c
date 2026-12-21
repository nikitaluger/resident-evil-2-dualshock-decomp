/* draft from the matched look-alike runEnemyIdleStateHandler (100% similar), tried by autopilot */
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

extern M2C_UNK gActorRoutineTable;

/**
 * Calls the per-frame actor routine selected by the routine id in the low byte at work+6 from
 * gActorRoutineTable. The table holds the actor update routines (motion sequence, water motion, AI
 * turn, per-type enemy updates) and many no-op slots; routines advance the id at +6 and the phase byte
 * at +7.
 */
void runActorRoutine(void *work) {
    ((void (*)()) *((M2C_UNK *)((s8 *)&gActorRoutineTable + (M2C_FIELD(work, u8 *, 6) * 4))))();
}
