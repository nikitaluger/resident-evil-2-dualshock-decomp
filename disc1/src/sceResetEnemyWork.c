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

/**
 * Scene opcode handler: marks the current enemy work active (Be_flg = 1), clears high type bits
 * (keeping the low 12 bits for small ids), clears the neck flag, and advances the command stream by
 * one byte.
 */
s32 sceResetEnemyWork(void *arg0) {
    void *pEm;

    pEm = M2C_FIELD(arg0, M2C_UNK **, 0x154);
    M2C_FIELD(pEm, s32 *, 4) = 1;
    if ((u8) M2C_FIELD(pEm, u8 *, 8) < 0x10U) {
        M2C_FIELD(pEm, u16 *, 0x10E) = (u16) (M2C_FIELD(pEm, u16 *, 0x10E) & 0xFFF);
    }
    M2C_FIELD(pEm, s8 *, 0x1C0) = 0;
    M2C_FIELD(pEm, u16 *, 0x10E) = (u16) (M2C_FIELD(pEm, u16 *, 0x10E) & 0xAFFF);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 1);
    return 1;
}
