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

extern s32 gGameStatusFlags[];

/**
 * SCE enemy-neck command: takes the enemy held by the SCE work (pSce->pEnemy at 0x154), sets its
 * routine word to 0x604, puts its neck in mode 0x92 aiming at itself, sets type bits 0x5000 while
 * clearing 0x400, clears status-flag bit 0x10000000, resets the halfwords at 0x156/0x162 to -1,
 * advances the command stream by one byte and returns 1.
 */
s32 sceInitEnemyNeck(void *pSce) {
    void *pEnemy;

    pEnemy = M2C_FIELD(pSce, s32 **, 0x154);
    M2C_FIELD(pEnemy, s32 *, 4) = 0x604;
    M2C_FIELD(pEnemy, u8 *, 0x1C0) = 0x92;
    M2C_FIELD(pEnemy, s32 **, 0x1B8) = pEnemy;
    M2C_FIELD(pEnemy, u16 *, 0x10E) = (u16) ((M2C_FIELD(pEnemy, u16 *, 0x10E) | 0x5000) & 0xFBFF);
    gGameStatusFlags[0] &= 0xEFFFFFFF;
    M2C_FIELD(pEnemy, s16 *, 0x156) = -1;
    M2C_FIELD(pEnemy, s16 *, 0x162) = -1;
    M2C_FIELD(pSce, s32 *, 0x1C) += 1;
    return 1;
}
