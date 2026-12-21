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

M2C_UNK spawnEspEffect(M2C_UNK, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK stageSoundEffect(M2C_UNK, s32 *);              /* extern */
extern M2C_UNK gIdentityMatrix;
extern void *gEspCurrent;

/**
 * Reads the current ESP work's position, plays that effect's positional sound, spawns effect
 * 0x030F1400 there with an identity matrix, then clears the work's routine and motion fields so it
 * restarts.
 */
void espRestartCurrent(void) {
    s32 pos[3];
    void *pEsp;

    pos[0] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x34);
    pos[1] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x36);
    pos[2] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x38);
    stageSoundEffect(0x03060001, pos);
    spawnEspEffect(0x030F1400, 0, &gIdentityMatrix, gEspCurrent + 0x34);
    pEsp = gEspCurrent;
    M2C_FIELD(pEsp, s8 *, 9) = 0;
    M2C_FIELD(pEsp, s8 *, 8) = 0;
    pEsp = gEspCurrent;
    M2C_FIELD(pEsp, s16 *, 0xE) = 0;
    M2C_FIELD(pEsp, s16 *, 0xC) = 0;
    M2C_FIELD(pEsp, s32 *, 0) = 0;
}



