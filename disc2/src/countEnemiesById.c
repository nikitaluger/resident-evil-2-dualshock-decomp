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

extern EnemyPtrRange gEnemyPtrRange;

/* Counts active enemies matching targetId (excluding pExclude), optionally writing up to maxOut
 * of them to ppOut; returns the total found. */
int countEnemiesById(EnemyHeader *pExclude, EnemyHeader **ppOut, unsigned int targetId, unsigned int maxOut) {
    unsigned int count;
    EnemyHeader *pEnemy;
    void **ppEm;

    count = 0;
    for (ppEm = gEnemyPtrRange.pEnemy; ppEm != gEnemyPtrRange.ppEnemy_end; ppEm++) {
        pEnemy = (EnemyHeader *) *ppEm;
        if ((pEnemy->Be_flg & 1) && pEnemy->Id == targetId && pEnemy != pExclude) {
            count++;
            if (ppOut != 0 && maxOut != 0) {
                *ppOut++ = pEnemy;
                maxOut--;
            }
        }
    }
    return count;
}
