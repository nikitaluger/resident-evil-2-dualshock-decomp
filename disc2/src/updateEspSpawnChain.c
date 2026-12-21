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

u8 spawnEsp(s32 arg0, s16 arg1, void *arg2, void *arg3);
void espSnapToFloor(void);
extern void *gEspWork;
#define gEspCurrent gEspWork

typedef struct {
    char pad0[0x1];
    u8 m1;
    char pad2[0x26];
    s16 m28;
    char pad2A[0x52];
} IndexedRow;
extern IndexedRow D_800D8CC2[];
#define D_800D8D0A D_800D8CC2

/**
 * Advances the ESP spawn chain of the current work: after a four-frame delay it spawns the child
 * effect selected by the spawn kind at +0x1B, records the child's initial state in the ESP work array,
 * then snaps the work to the floor and moves it to routine 0x35.
 */
void updateEspSpawnChain(void) {
    u8 slot;

    if (M2C_FIELD(gEspCurrent, s16 *, 0x42) >= 4) {
        if (M2C_FIELD(gEspCurrent, s8 *, 0x1B) != 0) {
            if (M2C_FIELD(gEspCurrent, s8 *, 0x1B) < 3) {
                slot = spawnEsp(M2C_FIELD(gEspCurrent, u16 *, 0x3A) | 0x0A000000, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
                if (slot < 0xFF) {
                    D_800D8D0A[slot].m1 = M2C_FIELD(gEspCurrent, u8 *, 0x1B) + 1;
                }
            }
        } else {
            slot = spawnEsp(M2C_FIELD(gEspCurrent, u16 *, 0x3A) | 0x0A000000, M2C_FIELD(gEspCurrent, s16 *, 0x22), M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
            if (slot < 0xFF) {
                D_800D8D0A[slot].m1 = 1;
                D_800D8D0A[slot].m28 = 1;
            }
        }
        espSnapToFloor();
        M2C_FIELD(gEspCurrent, u8 *, 1) = 0x35;
    } else {
        M2C_FIELD(gEspCurrent, s16 *, 0x42) = M2C_FIELD(gEspCurrent, s16 *, 0x42) + 1;
    }
}
