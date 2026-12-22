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

s32 cdWaitDataSync(s32 waitForSet);

/**
 * Waits for the CD data-sync status bit.
 * Forwards waitForSet to cdWaitDataSync (non-zero waits for the bit to be set)
 * and returns its result: 1 when the bit is set, 0 when it is clear, -1 on
 * timeout.
 */
s32 waitCdDataSync(s32 waitForSet) {
    return cdWaitDataSync(waitForSet);
}
