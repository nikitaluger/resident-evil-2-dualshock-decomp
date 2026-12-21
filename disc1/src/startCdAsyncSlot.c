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

M2C_UNK closeThread(s32);                         /* extern */
M2C_UNK changeThread(M2C_UNK);                     /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern void *gCurCdAsyncSlot;

/**
 * Starts a CD async request in the current slot: marks the slot busy (state 2) and stores the entry
 * point to run. With interrupts disabled it closes the slot's old thread handle, then reschedules so
 * the update loop can open the new thread.
 */
void startCdAsyncSlot(s32 entryPoint) {
    void *slot;

    slot = gCurCdAsyncSlot;
    M2C_FIELD(slot, s16 *, 0) = 2;
    M2C_FIELD(slot, s32 *, 4) = entryPoint;
    EnterCriticalSection();
    closeThread(M2C_FIELD(slot, s32 *, 8));
    ExitCriticalSection();
    changeThread(0xFF000000);
}
