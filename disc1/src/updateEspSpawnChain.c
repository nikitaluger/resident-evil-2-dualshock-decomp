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

u8 spawnEspEffect(s32 arg0, s16 arg1, void *arg2, void *arg3);
void espSnapToFloor(void);
extern void *gEspCurrent;

/* Strided view of the ESP slot array, starting 0x1A bytes into each (0x7C-byte)
   slot: the spawn-chain depth at +0x1B and the spawn delay counter at +0x42. */
typedef struct {
    char pad0[0x1];
    u8 spawnDepth;
    char pad2[0x26];
    s16 spawnTimer;
    char pad2A[0x52];
} EspSlotSpawnState;
extern EspSlotSpawnState D_800D8D0A[];

/**
 * Grows the current ESP effect (gEspCurrent) into a chain of child effects.
 * Each slot waits four frames on its spawn timer, then spawns one child with the
 * packed effect id/type, direction, matrix and hot-spot vector, carrying a spawn
 * depth one higher (no child past depth 3), and finally switches the slot to
 * routine 0x35. While the timer is still short of four it only counts up.
 */
void updateEspSpawnChain(void) {
    u8 slot;

    if (M2C_FIELD(gEspCurrent, s16 *, 0x42) >= 4) {
        if (M2C_FIELD(gEspCurrent, s8 *, 0x1B) != 0) {
            if (M2C_FIELD(gEspCurrent, s8 *, 0x1B) < 3) {
                slot = spawnEspEffect(M2C_FIELD(gEspCurrent, u16 *, 0x3A) | 0x0A000000, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
                if (slot < 0xFF) {
                    D_800D8D0A[slot].spawnDepth = M2C_FIELD(gEspCurrent, u8 *, 0x1B) + 1;
                }
            }
        } else {
            slot = spawnEspEffect(M2C_FIELD(gEspCurrent, u16 *, 0x3A) | 0x0A000000, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
            if (slot < 0xFF) {
                D_800D8D0A[slot].spawnDepth = 1;
                D_800D8D0A[slot].spawnTimer = 1;
            }
        }
        espSnapToFloor();
        M2C_FIELD(gEspCurrent, u8 *, 1) = 0x35;
    } else {
        M2C_FIELD(gEspCurrent, s16 *, 0x42) = M2C_FIELD(gEspCurrent, s16 *, 0x42) + 1;
    }
}
