/* identical to func_8005CF70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8009568C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern u32 gCdWatchdogCount;

/**
 * Increments the CD watchdog counter during CD loads and, once it reaches the timeout threshold,
 * enters a critical section to issue the watchdog event call.
 */
void cdWatchdog(void) {
    u32 watchdogCount;

    watchdogCount = gCdWatchdogCount + 1;
    gCdWatchdogCount = watchdogCount;
    if (watchdogCount >= 0x65U) {
        EnterCriticalSection();
        func_8009568C(0xF0000009, 0x20);
        ExitCriticalSection();
    }
}
