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
extern M2C_UNK gIdentityMatrix; /* fixed-point identity matrix */
extern void *gEspCurrent;

/* The fields of the current ESP effect (ESP_WORK) that this routine touches. */
typedef struct {
    s8 routine0;   /* 0x00 */
    s8 routine1;   /* 0x01 */
    s8 pad02[0x32];
    s16 posX;      /* 0x34 */
    s16 posY;      /* 0x36 */
    s16 posZ;      /* 0x38 */
    u16 mag;       /* 0x3A */
} EspCurrent;

/**
 * Spawns ESP effect 0x14 (type 0) at the current effect's position, reusing its
 * magnitude and an identity matrix, and resets the current slot's two routine
 * bytes to 0x54 / 0.
 */
void spawnEsp14AtCurrent(void) {
    ((EspCurrent *)gEspCurrent)->routine0 = 0x54;
    ((EspCurrent *)gEspCurrent)->routine1 = 0;
    spawnEspEffect(((EspCurrent *)gEspCurrent)->mag | 0x14000000, 0, &gIdentityMatrix,
             &((EspCurrent *)gEspCurrent)->posX);
}
