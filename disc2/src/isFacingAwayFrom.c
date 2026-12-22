/* identical to isFacingAwayFrom in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s16 getDirectionAngle(s16, s16, s16, s16);              /* extern */

/**
 * Returns non-zero when the second actor's facing angle lies within a quarter turn of the direction
 * pointing away from the first actor, i.e. when the second actor is not facing the first. AI callers
 * use a zero result as "is facing me" to pick reaction actions.
 */
s32 isFacingAwayFrom(void *origin, void *actor) {
    return (((M2C_FIELD(actor, s16 *, 0x76) - getDirectionAngle(M2C_FIELD(origin, s16 *, 0x38), M2C_FIELD(origin, s16 *, 0x40), M2C_FIELD(actor, s16 *, 0x38), M2C_FIELD(actor, s16 *, 0x40))) + 0x400) & 0xFFF) < 0x800;
}
