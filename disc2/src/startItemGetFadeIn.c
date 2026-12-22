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

void fadeSet(u16 attr, s16 add, u32 mask, u32 pri); /* extern */
extern s8 gItemGetSequenceStep;

/**
 * Starts the fade-in for the item-acquisition screen: fills fade entry 0
 * (attribute 2, additive offset 0x1800, all channels, priority 1) and sets the
 * item-get sequence step to 1.
 */
void startItemGetFadeIn(void) {
    fadeSet(0x200, 0x1800, 7, 1);
    gItemGetSequenceStep = 1;
}
