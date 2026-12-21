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

/**
 * Resets animation timer/state fields on a weapon parts-work entry (part 20, or part 17 when the actor
 * id is 0x0E) at the end of an ESP weapon action.
 */
void espResetWeaponPartState(void *work) {
    s32 partsBase;
    void *part;

    partsBase = M2C_FIELD(work, s32 *, 0x198);
    part = partsBase + 0xD70;
    if (M2C_FIELD(work, u8 *, 8) == 0xE) {
        part = partsBase + 0xB6C;
    }
    M2C_FIELD(part, s16 *, 0x84) = 0;
    M2C_FIELD(part, s8 *, 0x7A) = 0;
    M2C_FIELD(part, s16 *, 0x86) = 0;
}
