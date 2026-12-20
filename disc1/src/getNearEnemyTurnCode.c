s32 getTurnDirection(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gPlayerWork;
extern void *gNearEnemies[];
extern s32 gNearEnemySlot2;
extern u16 gNearEnemyDist[];

/**
 * Builds a turn-direction code for the player from the three nearest enemies: it counts the occupied
 * enemy slots, tests each enemy's position against the given work actor and against the player with
 * getTurnDirection (recording which side each is on and how many are within distThreshold), then maps
 * the collected flags to a small direction code.
 */
s32 getNearEnemyTurnCode(s32 *arg0, u32 arg1) {
    s32 *pSlot;
    s32 remaining;
    u32 turnFlags;
    u32 enemyCount;
    u32 closeCount;
    u16 *pDist;
    void **pEntries;
    void *pEnemy;

    turnFlags = 0;
    enemyCount = 0;
    remaining = 3;
    pSlot = &gNearEnemySlot2;
    do {
        if (*pSlot != 0) {
            enemyCount += 1;
        }
        remaining -= 1;
        pSlot -= 1;
    } while (remaining != 0);
    closeCount = 0;
    remaining = enemyCount - 1;
    if (enemyCount == 0) {
        return 0;
    }
    pDist = gNearEnemyDist;
    pEntries = gNearEnemies;
    do {
        pEnemy = *pEntries;
        if (*pDist < arg1) {
            if (getTurnDirection(arg0, *(s32 *)((u8 *)pEnemy + 0x38), *(s32 *)((u8 *)pEnemy + 0x40), 0x400) == 0) {
                turnFlags |= 0x10000;
            } else {
                turnFlags |= 0x20000;
            }
            closeCount += 1;
        }
        if (getTurnDirection(&gPlayerWork, *(s32 *)((u8 *)pEnemy + 0x38), *(s32 *)((u8 *)pEnemy + 0x40), 0x400) == 0) {
            turnFlags |= 1;
        } else {
            turnFlags |= 2;
        }
        pDist += 1;
        pEntries += 1;
    } while (remaining-- != 0);
    if (enemyCount == 0) {
        return 0;
    } else {
        if ((turnFlags & 0xFFFF0000) != 0) {
            if (closeCount >= 2) {
                return (turnFlags >> 15) + 3;
            }
            return (turnFlags >> 15) - 1;
        }
        if (enemyCount >= 2) {
            return turnFlags * 2 + 4;
        }
        return turnFlags * 2;
    }
    return 0;
}
