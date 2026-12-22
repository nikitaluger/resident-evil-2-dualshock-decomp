/* identical to getTurnStepTowardAngle in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Returns a signed turn step toward targetAngle from the entity's current yaw (+0x76), or 0 when the
 * remaining angle is within one step.
 */
s32 getTurnStepTowardAngle(void *entity, s32 targetAngle, s32 step) {
    u32 delta;

    delta = (step + (targetAngle - M2C_FIELD(entity, u16 *, 0x76))) & 0xFFF;
    if ((s32) delta < (s16) step * 2) {
        return 0;
    }
    if (delta > 0x800) {
        return -(s16) step;
    }
    return (s16) step;
}
