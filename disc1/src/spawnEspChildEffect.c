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

M2C_UNK spawnEspEffect(s32, M2C_UNK, M2C_UNK *, void *); /* extern */
extern M2C_UNK gIdentityMatrix;
extern void *gEspCurrent;

/**
 * Per-frame ESP effect helper: if the current effect has a pending child count, it spawns a child
 * effect on every other frame (even count) when the effect's position is not the origin, then
 * decrements the count.
 */
void spawnEspChildEffect(void) {
    u8 childCount;

    childCount = M2C_FIELD(gEspCurrent, u8 *, 2);
    if (childCount != 0) {
        if (!(childCount & 1) && ((M2C_FIELD(gEspCurrent, s16 *, 0x34) + M2C_FIELD(gEspCurrent, s16 *, 0x36) + M2C_FIELD(gEspCurrent, s16 *, 0x38)) != 0)) {
            spawnEspEffect((M2C_FIELD(gEspCurrent, u16 *, 0x3A) + 0xB00) | 0x03090000, 0, &gIdentityMatrix, gEspCurrent + 0x34);
        }
        M2C_FIELD(gEspCurrent, u8 *, 2) = (u8) (M2C_FIELD(gEspCurrent, u8 *, 2) - 1);
    }
}
