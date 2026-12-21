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

s32 Rnd();                                /* extern */
M2C_UNK spawnEspEffect(s32, s16, s32, void *);       /* extern */
extern void *gEspCurrent;

/**
 * Spawns three related ESP effects (id 0x09, type offsets 0-2 from Free0) at the current slot's hot
 * position with a random direction, then advances the slot routine to 0x2A.
 */
void espSpawnTripleEffect09(void) {
    /* Free0 (+2) selects the base type; Hot_x (+0x2C) is passed as the position vector, pMat (+0x6C) as matrix. */
    spawnEspEffect((M2C_FIELD(gEspCurrent, u8 *, 2) << 0x10) | 0x09000800, (s16) (Rnd() * 0x10), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C);
    spawnEspEffect(((M2C_FIELD(gEspCurrent, u8 *, 2) + 1) << 0x10) | 0x09001000, (s16) (Rnd() * 0x10), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C);
    spawnEspEffect(((M2C_FIELD(gEspCurrent, u8 *, 2) + 2) << 0x10) | 0x09000C00, (s16) (Rnd() * 0x10), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C);
    /* Routine0 (+0) = 0x2A */
    M2C_FIELD(gEspCurrent, s8 *, 0) = 0x2A;
}
