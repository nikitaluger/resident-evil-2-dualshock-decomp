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

M2C_UNK updateSlideEffect(M2C_UNK);                     /* extern */
extern s32 gGameStatusFlags;

/**
 * Picks the slide/wipe wave mode from gGameStatusFlags (1 when bit 3 is set, otherwise 2 when bit 2 is
 * set) and, only if one of those bits is set, advances the slide effect with that mode.
 */
void updateSlideEffectFromFlags(void) {
    M2C_UNK waveMode;

    if (gGameStatusFlags & 8) {
        waveMode = 1;
        goto block_3;
    }
    waveMode = 2;
    if (gGameStatusFlags & 4) {
block_3:
        updateSlideEffect(waveMode);
    }
}
