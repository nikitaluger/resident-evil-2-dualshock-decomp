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

M2C_UNK kageSetColor(void *, M2C_UNK);             /* extern */

/**
 * Advances the Kage sprite owned by an actor. On the first frame it sets the sprite colour and arms a
 * 60-frame timer; every frame it moves the sprite 8 pixels right and down, and when the timer runs out
 * the actor's state becomes 2 (finished).
 */
void updateKageSprite(void *actor) {
    u16 timer;
    s32 state;
    void *kage;

    state = M2C_FIELD(actor, u8 *, 5);
    kage = M2C_FIELD(actor, M2C_UNK **, 0x16C);
    if (state != 1) {
        if ((state < 2) && (state == 0)) {
            M2C_FIELD(actor, u8 *, 5) = 1U;
            kageSetColor(kage, 0xBFBF10);
            M2C_FIELD(actor, u16 *, 0x158) = 0x3CU;
            goto block_4;
        }
    } else {
block_4:
        M2C_FIELD(kage, u16 *, 4) = (u16) (M2C_FIELD(kage, u16 *, 4) + 8);
        M2C_FIELD(kage, u16 *, 6) = (u16) (M2C_FIELD(kage, u16 *, 6) + 8);
        timer = M2C_FIELD(actor, u16 *, 0x158);
        M2C_FIELD(actor, u16 *, 0x158) = (u16) (timer - 1);
        if (timer == 0) {
            M2C_FIELD(actor, u8 *, 5) = 2U;
        }
    }
}



