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

M2C_UNK espCall(M2C_UNK, s16, s32, s16 *);    /* extern */

/**
 * Spawns a fixed set of ESP effects at the work object's effect position when its state byte at 0x14D
 * is 1.
 */
void spawnEffectsByState1(void *work) {
    s16 hotSpot[3];
    s32 effectPos;

    if (M2C_FIELD(work, u8 *, 0x14D) == 1) {
        effectPos = M2C_FIELD(work, s32 *, 0x198) + 0x7AC;
        hotSpot[0] = 0;
        hotSpot[1] = 0x44C;
        hotSpot[2] = 0;
        espCall(0x01002000, 0, effectPos, hotSpot);
        espCall(0x020D1000, M2C_FIELD(work, s16 *, 0x76), effectPos, hotSpot);
        espCall(0x030A1A00, 0, effectPos, hotSpot);
        hotSpot[0] = 0x12C;
        hotSpot[1] = -0x384;
        espCall(0x030A1500, 0, effectPos, hotSpot);
    }
}


