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

M2C_UNK stageSoundEffect(s32, void *);                 /* extern */

/* Reads the entity's sound flag pointer at +0x178; if bit 0x100000 is set, stages a 3D sound effect at the entity's position (+0x38) using sound bits from the flag value. */ void checkEntitySoundEffect2(void *pEntity) {
    s32 soundFlags;

    soundFlags = *M2C_FIELD(pEntity, s32 **, 0x178);
    if (soundFlags & 0x100000) {
        stageSoundEffect((soundFlags & 0xF0000) | 0x01000001, pEntity + 0x38);
    }
}
