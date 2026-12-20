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

s32 getDirectionAngle(s32, s32, s32, s32);
s32 limitTurnDirection(s32, s16, s16, s32 *);
u32 SquareRoot0(s32, s32);
extern void *gGame[];
extern void *gPlayerEm;
extern u8 gEnemyNum;

/**
 * Scans the active enemy list from slot 2 and returns the nearest enemy that is active, alive, in a
 * valid type and lies inside a +/- halfAngle sector around baseDir within maxDist; returns the player
 * work when none qualifies.
 */
void *findNearestEnemyInSector(void *pPos, s16 baseDir, u32 maxDist, s16 halfAngle) {
    s32 turnDir;
    s32 dx;
    s16 targetDir;
    s32 dxSq;
    s32 dz;
    u32 dist;
    u32 nearestDist;
    void **ppScan;
    void **pGame;
    void *pOther;
    void *pNearest;

    pNearest = NULL;
    pGame = gGame;
    if (gEnemyNum != 0) {
        nearestDist = maxDist;
        ppScan = pGame + 0xF0D;
        do {
            pOther = *ppScan;
            if ((M2C_FIELD(pOther, s32 *, 0) & 1) && !(M2C_FIELD(pOther, u16 *, 0x10E) & 0xE000)) {
                dx = M2C_FIELD(pPos, s32 *, 0) - M2C_FIELD(pOther, s32 *, 0x38);
                dxSq = dx * dx;
                dz = M2C_FIELD(pPos, s32 *, 8) - M2C_FIELD(pOther, s32 *, 0x40);
                turnDir = dx;
                dist = SquareRoot0(dxSq + (dz * dz), dxSq);
                targetDir = getDirectionAngle(M2C_FIELD(pPos, s32 *, 0), M2C_FIELD(pPos, s32 *, 8), M2C_FIELD(pOther, s32 *, 0x38), M2C_FIELD(pOther, s32 *, 0x40));
                if ((M2C_FIELD(pOther, s16 *, 0x156) >= 0) && (limitTurnDirection(targetDir, baseDir, halfAngle, &turnDir) == 0) && (dist < nearestDist)) {
                    nearestDist = dist;
                    pNearest = pOther;
                }
              ppScan += 1;
            }
            else
            {
              ppScan += 1;
            }
        } while (ppScan != M2C_FIELD(pGame, void **, 0x214C));
        if (pNearest != NULL) {
            return pNearest;
        }
    }
    return gPlayerEm;
}
