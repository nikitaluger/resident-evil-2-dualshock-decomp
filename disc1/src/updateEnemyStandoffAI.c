extern void *gNearEnemies;
extern u16 gNearEnemyDist;
void turnTowardPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Enemy AI standoff state: initializes a 0x32-frame timer, transitions to close-attack (0xB01) when
 * very near or to retreat (0xD01) when the timer expires/far away, then turns toward a nearby enemy's
 * X position or the stored target point.
 */
void updateEnemyStandoffAI(u8 *pEm) {
    s16 timer;
    s32 turnStep;
    s32 targetX;
    s32 targetZ;
    u16 dist;
    u16 nearDist;
    void *nearEnemy;

    nearEnemy = gNearEnemies;
    nearDist = gNearEnemyDist;
    if (pEm[6] == 0) {
        *(s16 *)(pEm + 0x158) = 0x32;
    }
    timer = *(s16 *)(pEm + 0x158);
    if (timer != 0) {
        *(s16 *)(pEm + 0x158) = timer - 1;
    }
    dist = *(u16 *)(pEm + 0x21E);
    if (dist < 0x64) {
        *(s32 *)(pEm + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(pEm + 0x158) < 0x1E) && (dist >= 0x3E9)) {
        *(s32 *)(pEm + 4) = 0xD01;
        return;
    }
    if (*(s16 *)(pEm + 0x158) == 0) {
        *(s32 *)(pEm + 4) = 0xD01;
    }
    if ((nearDist < 0x5DC) && !(*(s32 *)(pEm + 0x110) & 1)) {
        turnStep = 0x30;
        targetX = *(s32 *)((u8 *)nearEnemy + 0x38);
        targetZ = *(s32 *)(pEm + 0x40);
        turnTowardPoint(pEm, targetX, targetZ, turnStep);
    } else {
        targetX = *(s16 *)(pEm + 0x1C4);
        targetZ = *(s16 *)(pEm + 0x1C6);
        turnStep = -0x30;
        turnTowardPoint(pEm, targetX, targetZ, turnStep);
    }
}
