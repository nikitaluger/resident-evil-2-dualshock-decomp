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

s32 spawnEsp();
s32 espAdvanceFrame();
extern char gEspWorkArray[];
extern void *gEspWork;

/**
 * Emits a pair of ESP bursts from the current ESP work: advances the work's
 * animation, sets its effect parameters, spawns each burst, and (when
 * spawnEsp returns a valid work slot) initializes the two spawned works with
 * effect ids 1 and 2 and their offsets.
 */
void espSpawnTwinBurst(void) {
    u32 espIndex;
    u32 espIndex2;
    void *pEsp;
    

    espAdvanceFrame();
    M2C_FIELD(gEspWork, s16 *, 0x46) = 0x800;
    M2C_FIELD(gEspWork, s16 *, 0x48) = 0x82;
    espIndex = spawnEsp((M2C_FIELD(gEspWork, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspWork, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspWork, u16 *, 0x3A), M2C_FIELD(gEspWork, s16 *, 0x22), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C) & 0xFF;
    if (espIndex < 0xFFU) {
        pEsp = (espIndex * 0x7C) + gEspWorkArray;
        M2C_FIELD(pEsp, s8 *, 0) = 1;
        M2C_FIELD(pEsp, s8 *, 0x1B) = 1;
        M2C_FIELD(pEsp, s16 *, 0x44) = 0x400;
        M2C_FIELD(pEsp, s16 *, 0x46) = 0x768;
        M2C_FIELD(pEsp, s16 *, 0x48) = 0xFC4;
    }
    espIndex2 = spawnEsp((M2C_FIELD(gEspWork, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspWork, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspWork, u16 *, 0x3A), M2C_FIELD(gEspWork, s16 *, 0x22), M2C_FIELD(gEspWork, s32 *, 0x6C), gEspWork + 0x2C) & 0xFF;
    if (espIndex2 < 0xFFU) {
        pEsp = (espIndex2 * 0x7C) + gEspWorkArray;
        M2C_FIELD(pEsp, s8 *, 0) = 1;
        M2C_FIELD(pEsp, s8 *, 0x1B) = 2;
        M2C_FIELD(pEsp, s16 *, 0x44) = 0xC00;
        M2C_FIELD(pEsp, s16 *, 0x46) = 0x898;
        M2C_FIELD(pEsp, s16 *, 0x48) = 0xFC4;
    }
}
