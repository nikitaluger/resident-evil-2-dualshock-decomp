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
M2C_UNK espSpawnEffectDirY(M2C_UNK, M2C_UNK, s32, s16 *, s16 *); /* extern */

/**
 * Spawns the ESP effects for one motion state (0x14D == 2) of the work: a set of effect calls anchored
 * at the parts pointer + 0x7AC, each with its own angle and parameter pair, ending with a directional
 * effect. Different motion states get different effect sets (see the sibling spawnEffectsByState
 * routines).
 */
void spawnEffectsByState6(void *pWork) {
    s16 effectParam[3];
    s16 direction[3];
    s32 pEffectPos;

    if (M2C_FIELD(pWork, u8 *, 0x14D) == 2) {
        pEffectPos = M2C_FIELD(pWork, s32 *, 0x198) + 0x7AC;
        effectParam[0] = 0x82;
        effectParam[1] = 0x2DA;
        effectParam[2] = 0;
        espCall(0x01001000, 0, pEffectPos, effectParam);
        effectParam[1] = 0x118;
        espCall(0x01041000, 0, pEffectPos, effectParam);
        espCall(0x01061000, (s16) (M2C_FIELD(pWork, u16 *, 0x76) + 0x800), pEffectPos, effectParam);
        espCall(0x030A0C00, 0, pEffectPos, effectParam);
        effectParam[1] = 0x33E;
        espCall(0x030C1000, 0, pEffectPos, effectParam);
        effectParam[1] = 0x38E;
        direction[2] = 0x400;
        direction[0] = 0;
        direction[1] = 0;
        espSpawnEffectDirY(0x01073000, 0, pEffectPos, effectParam, direction);
    }
}


