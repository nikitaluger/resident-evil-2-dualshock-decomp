/* identical to func_80097614 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Queues the 0x4C pad command in a pad work block: stores the flag in the command buffer, points the
 * transfer pointer at it and marks one byte pending. Used by the pad command/mode dispatch when
 * entering actuator setup.
 */
void padActPrepareCmd4C(void *padWork, s8 flag) {
    M2C_FIELD(padWork, s8 *, 0x36) = 0x4C;
    M2C_FIELD(padWork, M2C_UNK **, 0x2C) = (void *) (padWork + 0x24);
    M2C_FIELD(padWork, s8 *, 0x24) = flag;
    M2C_FIELD(padWork, s8 *, 0x35) = 1;
}
