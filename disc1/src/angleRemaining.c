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

/* Computes the signed remaining rotation from the enemy's facing (+0x76) toward targetDir in steps of addDir; returns 0 if within range, ±addDir otherwise. */ s32 angleRemaining(void *pEnemyWork, s32 targetDir, s32 addDir) {
    u32 rotDiff;

    rotDiff = (addDir + (targetDir - M2C_FIELD(pEnemyWork, u16 *, 0x76))) & 0xFFF;
    if ((s32) rotDiff < (s16) addDir * 2) {
        return 0;
    }
    if (rotDiff > 0x800) {
        return -(s16) addDir;
    }
    return (s16) addDir;
}
