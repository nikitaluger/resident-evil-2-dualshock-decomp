/* identical to func_80058E48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gGameStatusFlag[];

/**
 * SCE task command that disables an enemy's neck tracking by resetting its neck target to itself,
 * clearing the neck-active game flag, invalidating life values, and advancing the task data pointer.
 */
s32 sceDisableEnemyNeck(void *sceTask) {
    void *enemyWork;

    enemyWork = M2C_FIELD(sceTask, s32 **, 0x154);
    M2C_FIELD(enemyWork, s32 *, 4) = 0x604;
    M2C_FIELD(enemyWork, u8 *, 0x1C0) = 0x92;
    M2C_FIELD(enemyWork, s32 **, 0x1B8) = enemyWork;
    M2C_FIELD(enemyWork, u16 *, 0x10E) = (u16) ((M2C_FIELD(enemyWork, u16 *, 0x10E) | 0x5000) & 0xFBFF);
    gGameStatusFlag[0] &= 0xEFFFFFFF;
    M2C_FIELD(enemyWork, s16 *, 0x156) = -1;
    M2C_FIELD(enemyWork, s16 *, 0x162) = -1;
    M2C_FIELD(sceTask, s32 *, 0x1C) += 1;
    return 1;
}
