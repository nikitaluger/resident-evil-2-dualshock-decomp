/* identical to espAnimationUpdate in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 randByte(void);                          /* extern */
extern void *gEspWork;

/**
 * Advances an ESP particle effect's animation. It counts the frame timer down and, when it expires,
 * raises the effect flags and randomises the sprite offset; when the timer is idle and the active
 * animation index matches, it switches to the next animation entry, updates the frame byte, clears the
 * animation flags and restarts the timer with a random delay.
 */
void espAnimationUpdate(void) {
    s16 spriteOfs;
    u8 frameTimer;
    s32 pAnimEntry;

    frameTimer = M2C_FIELD(gEspWork, u8 *, 3);
    if (frameTimer != 0) {
        M2C_FIELD(gEspWork, u8 *, 3) = (u8) (frameTimer - 1);
        if (M2C_FIELD(gEspWork, u8 *, 3) == 0) {
            M2C_FIELD(gEspWork, u16 *, 0x18) = (u16) (M2C_FIELD(gEspWork, u16 *, 0x18) | 0x2003);
            spriteOfs = M2C_FIELD(gEspWork, u16 *, 0x3A) - ((randByte() % 10) * 0xA);
            M2C_FIELD(gEspWork, s16 *, 6) = spriteOfs;
            M2C_FIELD(gEspWork, s16 *, 4) = spriteOfs;
        }
    } else if (M2C_FIELD(gEspWork, u8 *, 0x21) == M2C_FIELD(gEspWork, u8 *, 2)) {
        M2C_FIELD(gEspWork, u8 *, 0x21) = (u8) M2C_FIELD(gEspWork, u8 *, 0xB);
        pAnimEntry = M2C_FIELD(gEspWork, s32 *, 0x70) + (M2C_FIELD(gEspWork, u8 *, 0x21) * 8);
        M2C_FIELD(gEspWork, u8 *, 0x20) = M2C_FIELD(pAnimEntry, u8 *, 2);
        M2C_FIELD(gEspWork, u16 *, 0x18) = (u16) (M2C_FIELD(gEspWork, u16 *, 0x18) & 0xDFFC);
        M2C_FIELD(gEspWork, u8 *, 3) = (u8) ((randByte() % 50) + 0x32);
    }
}


