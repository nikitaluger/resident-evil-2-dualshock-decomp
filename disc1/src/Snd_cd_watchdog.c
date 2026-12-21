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

M2C_UNK deliverEvent(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
extern u32 Cd_watchdog_cnt;

/**
 * CD watchdog tick: increments the CD watchdog counter and, on every 100th call, delivers the pending
 * CD event inside a critical section.
 */
void Snd_cd_watchdog(void) {
    u32 count;

    count = Cd_watchdog_cnt + 1;
    Cd_watchdog_cnt = count;
    if (count >= 0x65U) {
        EnterCriticalSection();
        deliverEvent(0xF0000009, 0x20);
        ExitCriticalSection();
    }
}
