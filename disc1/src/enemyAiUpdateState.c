extern u8 enemyRoutineIndex[];
extern void (*gEnemyNearbyTargetHandlers[])(u8 *, s32);
extern u8 gEnemy1HitFlag;
extern u8 *gNearEnemies;

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

/**
 * One AI tick for an enemy. It first updates the AI level byte at 0x151 (1 or 2) from the enemy's
 * distance ratio when Routine_2 is 0, then dispatches to the enemy type's AI handler from the
 * enemyRoutineIndex/gEnemyNearbyTargetHandlers tables when a nearby enemy exists, and finally turns toward the target
 * position and picks the next routine (turn or chase variants 0x101/0x201/0xC01/0xD01) from the
 * distance to it.
 */
void enemyAiUpdateState(u8 *pEnemy) {
    s32 turnDir;
    s32 distRatio;
    s32 nextRoutine;
    u16 dist;
    u8 *pNear;

    pNear = gNearEnemies;
    if (pEnemy[6] == 0) {
        *(s8 *)(pEnemy + 0x151) = 0;
        distRatio = (*(s16 *)(pEnemy + 0x156) << 0xC) / *(s16 *)(pEnemy + 0x162);
        if (gEnemy1HitFlag & 1) {
            *(s8 *)(pEnemy + 0x151) = 1;
        }
        if (distRatio < 0x7D0) {
            *(s8 *)(pEnemy + 0x151) = 1;
        }
        if (distRatio < 0x320) {
            *(s8 *)(pEnemy + 0x151) = 2;
        }
    }
    if (pNear != NULL) {
        gEnemyNearbyTargetHandlers[enemyRoutineIndex[pNear[8]]](pEnemy, *(u16 *)(pEnemy + 0x10E));
    }
    turnDir = getTurnDirection(pEnemy, *(s16 *)(pEnemy + 0x218), *(s16 *)(pEnemy + 0x21A), 0x400);
    dist = *(u16 *)(pEnemy + 0x21E);
    if (dist >= 0xBB9U) {
        nextRoutine = 0xC01;
        if (turnDir == 0) {
            nextRoutine = 0x101;
        }
        *(s32 *)(pEnemy + 4) = nextRoutine;
    } else if (dist >= 0x1771U) {
        nextRoutine = 0xD01;
        if (turnDir == 0) {
            nextRoutine = 0x201;
        }
        *(s32 *)(pEnemy + 4) = nextRoutine;
    }
}
