/* identical to func_80045588 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Spawns four ESP effect sprites when the actor/work state at offset 0x14D is 1, using the part matrix
 * at work+0x198+0x7AC and a local position offset (one call uses the actor facing angle).
 */
void spawnState1EspEffects(void *work) {
    s16 sp10[3];
    s32 partMatrix;

    if (M2C_FIELD(work, u8 *, 0x14D) == 1) {
        partMatrix = M2C_FIELD(work, s32 *, 0x198) + 0x7AC;
        sp10[0] = 0;
        sp10[1] = 0x44C;
        sp10[2] = 0;
        espCall(0x01002000, 0, partMatrix, sp10);
        espCall(0x020D1000, M2C_FIELD(work, s16 *, 0x76), partMatrix, sp10);
        espCall(0x030A1A00, 0, partMatrix, sp10);
        sp10[0] = 0x12C;
        sp10[1] = -0x384;
        espCall(0x030A1500, 0, partMatrix, sp10);
    }
}


