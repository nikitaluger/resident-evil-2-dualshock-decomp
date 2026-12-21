extern void *gNearestEnemy;
extern u16 gNearestEnemyDist;
void turnTowardPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Enemy standoff AI: runs a short reaction countdown and picks the next action
 * from the distance to its aim point -- 0xB01 (attack) when the target is very
 * close, 0xD01 when it is far or the countdown runs out.  Otherwise it turns
 * toward the nearest enemy when one is close, or toward its own target point.
 */
void updateEnemyStandoffAI(u8 *work) {
    s16 turnTimer;
    s32 addDir;
    s32 targetX;
    s32 targetZ;
    u16 dist;
    u16 nearestDist;
    void *nearest;

    nearest = gNearestEnemy;
    nearestDist = gNearestEnemyDist;
    if (work[6] == 0) {
        *(s16 *)(work + 0x158) = 0x32;
    }
    turnTimer = *(s16 *)(work + 0x158);
    if (turnTimer != 0) {
        *(s16 *)(work + 0x158) = turnTimer - 1;
    }
    dist = *(u16 *)(work + 0x21E);
    if (dist < 0x64) {
        *(s32 *)(work + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(work + 0x158) < 0x1E) && (dist >= 0x3E9)) {
        *(s32 *)(work + 4) = 0xD01;
        return;
    }
    if (*(s16 *)(work + 0x158) == 0) {
        *(s32 *)(work + 4) = 0xD01;
    }
    if ((nearestDist < 0x5DC) && !(*(s32 *)(work + 0x110) & 1)) {
        addDir = 0x30;
        targetX = *(s32 *)((u8 *)nearest + 0x38);
        targetZ = *(s32 *)(work + 0x40);
        turnTowardPoint(work, targetX, targetZ, addDir);
    } else {
        targetX = *(s16 *)(work + 0x1C4);
        targetZ = *(s16 *)(work + 0x1C6);
        addDir = -0x30;
        turnTowardPoint(work, targetX, targetZ, addDir);
    }
}
