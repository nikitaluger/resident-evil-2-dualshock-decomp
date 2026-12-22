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

s32 isEventFlagSet();
s32 Texture_Move();
extern char gEnemyModelVariantFlags[];

/**
 * Applies a pending model texture move: when the gating event flags are clear and the model's
 * texture-update bit 0x100 is set, it clears the bit and shifts the model's texture UVs/page with
 * Texture_Move.
 */
void updateModelTexture(void *model) {
    u16 flags;

    if ((isEventFlagSet((s32) &gEnemyModelVariantFlags, 5U) == 0) && (isEventFlagSet((s32) &gEnemyModelVariantFlags, 0xFU) == 0)) {
        flags = M2C_FIELD(model, u16 *, 0x10E);
        if (flags & 0x100) {
            M2C_FIELD(model, u16 *, 0x10E) = (u16) (flags & 0xFEFF);
            Texture_Move(M2C_FIELD(model, s32 *, 0x198) + 4, M2C_FIELD(model, u8 *, 0x104) + 2, 0, M2C_FIELD(model, u8 *, 0x105) + 0x1E2);
        }
    }
}
