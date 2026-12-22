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

M2C_UNK func_800953EC(s32);                         /* extern */
M2C_UNK func_800954F4();                            /* extern */
M2C_UNK func_800955AC();                            /* extern */
M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
M2C_UNK syscallB0(M2C_UNK);                     /* extern */

/**
 * Initializes the pad subsystem: opens the BIOS pad driver, installs pad hooks, then leaves critical section.
 */
void padInit(s32 mode) {
    syscallB0(0);
    EnterCriticalSection();
    func_800953EC(mode);
    func_800954F4();
    func_800955AC();
    ExitCriticalSection();
}
