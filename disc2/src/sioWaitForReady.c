/* identical to func_80096C58 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 isSioTimeout();                                /* extern */
extern s32 *g_sioStatReg;
extern void *g_sioRegs;

/**
 * Acks the SIO status register, waits for the busy bit to clear (with a timeout), then sets the SIO
 * ready bit; returns 1 on success, 0 on timeout.
 */
s32 sioWaitForReady(void) {
s32 *__repair_p1 = g_sioStatReg;
    void *__repair_cached_pointer = g_sioRegs;


    *__repair_p1 = -0x81;
    if (M2C_FIELD(__repair_cached_pointer, u16 *, 4) & 0x80) {
        for (;;) {
            if (isSioTimeout() != 0) {
                break;
            }
            if (!(M2C_FIELD(g_sioRegs, u16 *, 4) & 0x80)) {
                goto block_3;
            }
        }
    } else {
block_3:
        M2C_FIELD(g_sioRegs, u16 *, 0xA) = (u16) (M2C_FIELD(g_sioRegs, u16 *, 0xA) | 0x10);
        return 1;
    }
    return 0;
}
