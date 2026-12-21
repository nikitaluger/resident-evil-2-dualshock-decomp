/* identical to espSpawnRingBurst in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 randByte();
s32 spawnEsp();
extern void *gEspWork;

/**
 * Emits a ring of 10 ESP particles around the current ESP work slot, each with a randomly jittered
 * direction, then releases the slot.
 */
void espSpawnRingBurst(void) {
    u8 type;
    s32 count;
    s32 dirY;
    u32 espBit;
    s8 *pEsp;

    type = M2C_FIELD(gEspWork, u8 *, 0x1E);
    count = 10;
    do {
        count--;
        dirY = (s16)(M2C_FIELD(gEspWork, s16 *, 0x22) + (randByte() % 30) * 400);
        espBit = 0x1A000000 | M2C_FIELD(gEspWork, u16 *, 0x3A);
        spawnEsp(((type & 0xF8) << 16) | espBit, dirY, M2C_FIELD(gEspWork, void **, 0x6C), (s8 *)gEspWork + 0x2C);
    } while (count != 0);
    pEsp = (s8 *)gEspWork;
    M2C_FIELD(pEsp, u8 *, 1) = 0;
    M2C_FIELD(pEsp, u8 *, 0) = 0;
    M2C_FIELD(pEsp, u16 *, 0x18) = 0;
}
