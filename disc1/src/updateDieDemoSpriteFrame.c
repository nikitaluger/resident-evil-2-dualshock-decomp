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

extern M2C_UNK dieDemo;

/**
 * Advances the death-demo sprite animation: bumps the frame counter at +2 of
 * the sprite pointed to by dieDemo+0x208, and when the counter reaches 0xB5
 * (end of the animation) wraps it to 0 and clears the sprite's +0 field.
 */
void updateDieDemoSpriteFrame(void) {
    u16 frame;

    frame = M2C_FIELD(M2C_FIELD(&dieDemo, M2C_UNK **, 0x208), u16 *, 2) + 1;
    M2C_FIELD(M2C_FIELD(&dieDemo, M2C_UNK **, 0x208), u16 *, 2) = frame;
    if ((s16) frame >= 0xB5) {
        M2C_FIELD(M2C_FIELD(&dieDemo, M2C_UNK **, 0x208), u16 *, 2) = 0U;
        M2C_FIELD(M2C_FIELD(&dieDemo, M2C_UNK **, 0x208), s16 *, 0) = 0;
    }
}
