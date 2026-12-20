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

s32 Rnd(void);                          /* extern */
extern void *gEspCurrent;

/**
 * Advances the current effect sprite's animation: it counts down the frame timer, and either fires the
 * next burst (setting flags 0x2003 and randomising the vertical offset) or matches the animation
 * index, loads the next animation entry, clears the burst flags and arms a new random delay.
 */
void espAnimationUpdate(void) {
    s16 offsetY;
    u8 timer;
    s32 animEntry;

    timer = M2C_FIELD(gEspCurrent, u8 *, 3);
    if (timer != 0) {
        M2C_FIELD(gEspCurrent, u8 *, 3) = (u8) (timer - 1);
        if (M2C_FIELD(gEspCurrent, u8 *, 3) == 0) {
            M2C_FIELD(gEspCurrent, u16 *, 0x18) = (u16) (M2C_FIELD(gEspCurrent, u16 *, 0x18) | 0x2003);
            offsetY = M2C_FIELD(gEspCurrent, u16 *, 0x3A) - ((Rnd() % 10) * 0xA);
            M2C_FIELD(gEspCurrent, s16 *, 6) = offsetY;
            M2C_FIELD(gEspCurrent, s16 *, 4) = offsetY;
        }
    } else if (M2C_FIELD(gEspCurrent, u8 *, 0x21) == M2C_FIELD(gEspCurrent, u8 *, 2)) {
        M2C_FIELD(gEspCurrent, u8 *, 0x21) = (u8) M2C_FIELD(gEspCurrent, u8 *, 0xB);
        animEntry = M2C_FIELD(gEspCurrent, s32 *, 0x70) + (M2C_FIELD(gEspCurrent, u8 *, 0x21) * 8);
        M2C_FIELD(gEspCurrent, u8 *, 0x20) = M2C_FIELD(animEntry, u8 *, 2);
        M2C_FIELD(gEspCurrent, u16 *, 0x18) = (u16) (M2C_FIELD(gEspCurrent, u16 *, 0x18) & 0xDFFC);
        M2C_FIELD(gEspCurrent, u8 *, 3) = (u8) ((Rnd() % 50) + 0x32);
    }
}


