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

s32 spawnEspEffect();
s32 updateEspCurrentAnim();
extern char gEspSlots[];
extern void *gEspCurrent;

/**
 * Spawns a symmetric pair of child effects for the current ESP effect, using its packed
 * id/type/magnitude and hot-spot vector. Each spawned slot is marked active with its own direction
 * vector; the pair's X direction is mirrored (0x400 vs -0x400).
 */
void espSpawnTwinBurst(void) {
    u32 firstSlot;
    u32 secondSlot;
    void *slot;
    

    updateEspCurrentAnim();
    M2C_FIELD(gEspCurrent, s16 *, 0x46) = 0x800;
    M2C_FIELD(gEspCurrent, s16 *, 0x48) = 0x82;
    firstSlot = spawnEspEffect((M2C_FIELD(gEspCurrent, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspCurrent, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspCurrent, u16 *, 0x3A), M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C) & 0xFF;
    if (firstSlot < 0xFFU) {
        slot = (firstSlot * 0x7C) + gEspSlots;
        M2C_FIELD(slot, s8 *, 0) = 1;
        M2C_FIELD(slot, s8 *, 0x1B) = 1;
        M2C_FIELD(slot, s16 *, 0x44) = 0x400;
        M2C_FIELD(slot, s16 *, 0x46) = 0x768;
        M2C_FIELD(slot, s16 *, 0x48) = 0xFC4;
    }
    secondSlot = spawnEspEffect((M2C_FIELD(gEspCurrent, u8 *, 0x1C) << 0x18) | (M2C_FIELD(gEspCurrent, u8 *, 0x1E) << 0x10) | M2C_FIELD(gEspCurrent, u16 *, 0x3A), M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, s32 *, 0x6C), gEspCurrent + 0x2C) & 0xFF;
    if (secondSlot < 0xFFU) {
        slot = (secondSlot * 0x7C) + gEspSlots;
        M2C_FIELD(slot, s8 *, 0) = 1;
        M2C_FIELD(slot, s8 *, 0x1B) = 2;
        M2C_FIELD(slot, s16 *, 0x44) = 0xC00;
        M2C_FIELD(slot, s16 *, 0x46) = 0x898;
        M2C_FIELD(slot, s16 *, 0x48) = 0xFC4;
    }
}
