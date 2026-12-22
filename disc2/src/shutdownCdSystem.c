/* identical to func_80086C1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 setCdReadyCallback(s32); /* matched callee */
void cdAsyncIntInstall(s32); /* matched callee */
void cdSyncIntInstall(s32); /* matched callee */
M2C_UNK cdSetSyncCallback(M2C_UNK);                     /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern s8 *gCdStatPtr;
extern s8 *gCdReqPtr;
extern s32 gCdActive;

/* Shuts down/resets the CD subsystem under an interrupt critical section: depending on whether a CD is active, installs either a null sync or async IRQ handler, clears the ready callback, zeroes the CD stat and request pointers, then exits the critical section. */ void shutdownCdSystem(void) {
    EnterCriticalSection();
    if (gCdActive == 1) {
        cdSyncIntInstall(0);
        cdSetSyncCallback(0);
    } else {
        cdAsyncIntInstall(0);
        setCdReadyCallback(0);
    }
    *gCdStatPtr = 0;
    *(volatile s8 *)gCdReqPtr = 0;
    ExitCriticalSection();
}
