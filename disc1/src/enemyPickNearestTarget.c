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

s32 getTurnDirection(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void *gNearEnemies[];
extern u16 gNearEnemyDist[];

/**
 * Picks the nearest nearby enemy that lies inside the actor's facing half-plane (getTurnDirection
 * returns 0), falling back to the nearest one outside it. Scans the three gNearEnemies slots,
 * whose distances are kept in gNearEnemyDist.
 */
u32 enemyPickNearestTarget(void *actor) {
    register u32 Ok_lim;
    register u32 Ng_lim;
    s32 turnDir;
    s8 *nearEnemy;
    u16 *pDist;
    s8 **ppNear;
    s32 remaining;
    s8 *targetInFront;
    s8 *targetBehind;

    Ok_lim = 0x7FFFFFFF;
    Ng_lim = 0x7FFFFFFF;
    targetInFront = NULL;
    targetBehind = NULL;
    remaining = 2;
    pDist = gNearEnemyDist;
    ppNear = (s8 **)gNearEnemies;
    do {
        nearEnemy = *ppNear;
        if (nearEnemy != NULL) {
            turnDir = getTurnDirection(actor, M2C_FIELD(nearEnemy, s32 *, 0x38), M2C_FIELD(nearEnemy, s32 *, 0x40), 0x400);
            if (turnDir == 0) {
                if (*pDist < Ok_lim) {
                    targetInFront = nearEnemy;
                }
            } else if (*pDist < Ng_lim) {
                targetBehind = nearEnemy;
            }
            pDist++;
            ppNear++;
        } else {
            break;
        }
    } while (remaining-- != 0);
    if (targetInFront != NULL) {
        return (u32)targetInFront;
    }
    return (u32)targetBehind;
}
