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

/* Current ESP effect slot, seen only through the fields this routine reads:
 * the magnitude at 0x3A and the position vector at 0x34 (ESP_WORK layout). */
typedef struct {
    u8 pad00[0x34];
    s16 posX;
    s16 posY;
    s16 posZ;
    u16 mag;
} EspCurrentView;

extern EspCurrentView *gEspCurrent;

/**
 * Spawns a scaled copy of the current ESP effect: effect id 3, type 0x0B, at
 * the current effect's position, with magnitude 1.5x the current one and an
 * identity matrix. The low half of the packed id carries the new magnitude.
 */
void spawnScaledEspAtCurrent(void) {
    spawnEspEffect((gEspCurrent->mag * 0x96 / 100) | 0x030B0000, 0, &gIdentityMatrix,
             &gEspCurrent->posX);
}
