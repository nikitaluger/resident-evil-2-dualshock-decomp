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

s32 Rnd();
s32 spawnEspEffect();
extern void *gEspCurrent;

/** Spawns a burst of ten ESP effects from the current effect work: each particle gets
    the effect type packed with the work's code id, a direction spread randomly around
    the work's base angle, its spawn pointer and its position. Clears the work's trigger
    fields afterwards. */
void espSpawnRingBurst(void) {
    u8 effectType;
    s32 count;
    s32 direction;
    u32 spawnCode;
    s8 *esp;

    effectType = M2C_FIELD(gEspCurrent, u8 *, 0x1E);
    count = 10;
    do {
        count--;
        direction = (s16)(M2C_FIELD(gEspCurrent, s16 *, 0x22) + (Rnd() % 30) * 400);
        spawnCode = 0x1A000000 | M2C_FIELD(gEspCurrent, u16 *, 0x3A);
        spawnEspEffect(((effectType & 0xF8) << 16) | spawnCode, direction, M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
    } while (count != 0);
    esp = (s8 *)gEspCurrent;
    M2C_FIELD(esp, u8 *, 1) = 0;
    M2C_FIELD(esp, u8 *, 0) = 0;
    M2C_FIELD(esp, u16 *, 0x18) = 0;
}
