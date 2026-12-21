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

s32 getTurnDirection(void *self, s32 posX, s32 posZ, s32 addDir);
extern void *gNearestEnemy[];
extern u16 gNearestEnemyDist[];

/**
 * Picks a target among the three nearest actors: the closest one the enemy is
 * facing (getTurnDirection returns 0), or, when none is in front, the closest
 * one behind.  Returns the chosen actor, or NULL when the list is empty.
 */
u32 enemyAiPickNearestTarget(void *self) {
    register u32 frontDistLimit;
    register u32 behindDistLimit;
    s32 turnDir;
    s8 *candidate;
    u16 *pDist;
    s8 **ppNear;
    s32 slotsLeft;
    s8 *bestFront;
    s8 *bestBehind;

    frontDistLimit = 0x7FFFFFFF;
    behindDistLimit = 0x7FFFFFFF;
    bestFront = NULL;
    bestBehind = NULL;
    slotsLeft = 2;
    pDist = gNearestEnemyDist;
    ppNear = (s8 **)gNearestEnemy;
    do {
        candidate = *ppNear;
        if (candidate != NULL) {
            turnDir = getTurnDirection(self, M2C_FIELD(candidate, s32 *, 0x38), M2C_FIELD(candidate, s32 *, 0x40), 0x400);
            if (turnDir == 0) {
                if (*pDist < frontDistLimit) {
                    bestFront = candidate;
                }
            } else if (*pDist < behindDistLimit) {
                bestBehind = candidate;
            }
            pDist++;
            ppNear++;
        } else {
            break;
        }
    } while (slotsLeft-- != 0);
    if (bestFront != NULL) {
        return (u32)bestFront;
    }
    return (u32)bestBehind;
}
