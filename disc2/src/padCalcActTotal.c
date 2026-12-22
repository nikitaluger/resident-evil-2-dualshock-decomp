/* identical to func_80096F20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Calculates the total pad actuator payload size from the actuator header fields.
 * Returns the combined size used to reject oversized actuator data.
 */
s32 padCalcActTotal(void *pad) {
    s32 actOutBytes;
    s32 actTypeBytes;

    actOutBytes = ((s32) (M2C_FIELD(pad, u8 *, 0xE3) + 1) >> 1) * 4;
    actTypeBytes = (((M2C_FIELD(pad, u8 *, 0xE9) * 5) + 3) & 0xFFC) + 4;
    return actOutBytes + actTypeBytes + M2C_FIELD(pad, s32 *, 0xEC);
}
