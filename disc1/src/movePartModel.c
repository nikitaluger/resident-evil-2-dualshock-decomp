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
 * Moves the model data of one part to another in the owner's PARTS_W array: clears part 15's present
 * flag and, when owner->type has bit 0x800 set, copies part 15's TMD/packet pointers onto part 11 and
 * marks part 11 present.
 */
void movePartModel(void *owner) {
    void *parts;

    M2C_FIELD(M2C_FIELD(owner, M2C_UNK **, 0x198), s32 *, 0xA14) = 0;
    if (M2C_FIELD(owner, u16 *, 0x10E) & 0x800) {
        parts = M2C_FIELD(owner, M2C_UNK **, 0x198);
        M2C_FIELD(parts, s32 *, 0xA14) = 0;
        M2C_FIELD(parts, s32 *, 0x764) = 1;
        M2C_FIELD(parts, s32 *, 0x76C) = (s32) M2C_FIELD(parts, s32 *, 0xA1C);
        M2C_FIELD(parts, s32 *, 0x774) = (s32) M2C_FIELD(parts, s32 *, 0xA24);
        M2C_FIELD(parts, s32 *, 0x770) = (s32) M2C_FIELD(parts, s32 *, 0xA20);
        M2C_FIELD(parts, s32 *, 0x778) = (s32) M2C_FIELD(parts, s32 *, 0xA28);
    }
}
