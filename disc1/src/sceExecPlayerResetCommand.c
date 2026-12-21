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

extern s32 gPlayerRoutine;
extern s16 gPlayerPoison;
extern s8 gPlayerPoisonDown;

/**
 * SCE script command: puts the player back into the normal routine handler set (Routine_0 = 1,
 * sub-routine 0), clears the poison timer and poison-down flag, advances the command stream by one
 * byte and returns 1.
 */
s32 sceExecPlayerResetCommand(void *pSce) {
    s32 pCmd;
    pCmd = M2C_FIELD(pSce, s32 *, 0x1C);
    gPlayerRoutine = 1;
    M2C_FIELD(pSce, s32 *, 0x1C) = pCmd + 1;
    gPlayerPoison = 0;
    gPlayerPoisonDown = 0;
    return 1;
}


