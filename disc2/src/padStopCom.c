/* identical to func_8009652C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK EnterCriticalSection();                            /* extern */
M2C_UNK ExitCriticalSection();                            /* extern */
M2C_UNK syscallC0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80096CDC(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK gPadSioCallbackLink;

/**
 * Stops pad (controller) communication: inside a critical section it restores the root counter 3
 * (vblank timer) setting and unregisters the pad SIO callback block at gPadSioCallbackLink, then re-enables
 * interrupts. Counterpart of the pad start routine at 0x80096418.
 */
void padStopCom(void) {
    EnterCriticalSection();
    syscallC0(3, 1);
    func_80096CDC(2, &gPadSioCallbackLink);
    ExitCriticalSection();
}
