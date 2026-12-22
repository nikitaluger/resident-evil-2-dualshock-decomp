/* identical to stepEspEffectTimer in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gEspWork;

/**
 * Counts down the ESP work timer and clears the ESP active/state fields when it expires.
 */
void stepEspEffectTimer(void) {
    u8 *p;

    p = gEspWork;
    if (M2C_FIELD(p, u8 *, 2) != 0) {
        M2C_FIELD(p, u8 *, 2)--;
    } else {
        M2C_FIELD(p, s8 *, 1) = 0;
        M2C_FIELD(p, s8 *, 0) = 0;
        M2C_FIELD(p, s16 *, 0x18) = 0;
    }
}
