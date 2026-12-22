/* identical to func_80033D08 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK taskSleep(M2C_UNK);                     /* extern */
M2C_UNK doorExFt4Trans(M2C_UNK *);                   /* extern */
extern s32 gGameStatusFlag;
extern M2C_UNK gDoorTransitionWork;

/**
 * Drives a door transition to completion. While the game-status flag has bit 0x20 set it advances one
 * door-transition step and sleeps one task tick, so it blocks the calling task until the transition
 * finishes.
 */
void runDoorTransitionLoop(void) {
    if (gGameStatusFlag & 0x20) {
        do {
            doorExFt4Trans(&gDoorTransitionWork);
            taskSleep(1);
        } while (gGameStatusFlag & 0x20);
    }
}
