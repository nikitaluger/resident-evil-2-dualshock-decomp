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
 * Clears a per-part state field (offset 0x70) for every part in an enemy work's parts array.
 * Used by the character-select screen to disable parts for locked/unavailable character slots.
 */
void resetEnemyPartsState(void *enemyWork) {
    s32 partCount;
    void *part;

    partCount = M2C_FIELD(enemyWork, u8 *, 0x107);
    part = M2C_FIELD(enemyWork, M2C_UNK **, 0x198);
    do {
        M2C_FIELD(part, s32 *, 0x70) = 0;
        partCount -= 1;
        part += 0xAC;
    } while (partCount != 0);
}
