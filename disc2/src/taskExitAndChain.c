/* identical to func_8003208C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK closeTaskHandle(s32);                         /* extern */
M2C_UNK switchToKernel(M2C_UNK);                     /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern void *gCurrentTask;

/**
 * Prepares the current task to start with the given parameter, closes its old
 * event handle, and chains execution to the new task entry.
 */
void taskExitAndChain(s32 startParam) {
    void *task;

    task = gCurrentTask;
    M2C_FIELD(task, s16 *, 0) = 2;
    M2C_FIELD(task, s32 *, 4) = startParam;
    EnterCriticalSection();
    closeTaskHandle(M2C_FIELD(task, s32 *, 8));
    ExitCriticalSection();
    switchToKernel(0xFF000000);
}
