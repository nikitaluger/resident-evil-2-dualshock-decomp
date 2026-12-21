extern u8 *gNearestEnemy;
extern u16 gNearestEnemyDist;
u8 *enemyAiPickNearestTarget(u8 *arg0);
u32 enemyAiPickAlternateTarget(u8 *arg0, u8 *arg1);

/**
 * Tries to start an attack on the nearest enemy.  For command 0xA it re-picks
 * the nearest target, switching to an alternate one when the target is behind
 * it; then, if the target faces it and is close enough, it sets the attack
 * action, stores the target and raises the attack direction flags.
 */
void enemyAiTryStartAttack(u8 *pEnemy, s32 command) {
    u8 *pTarget;
    s32 subCommand;
    u16 nearestDist;
    s32 posDiff;
    u32 angleDiff;
    u16 attackFlags;

    pTarget = gNearestEnemy;
    subCommand = command & 0xF;
    nearestDist = gNearestEnemyDist;
    if (subCommand == 0xA) {
        pTarget = enemyAiPickNearestTarget(pEnemy);
        if (pTarget != NULL) {
            if (*(s16 *)(pTarget + 0x156) < 0) {
                pTarget = (u8 *)enemyAiPickAlternateTarget(pEnemy, pTarget);
            }
        }
    }
    if (pTarget != NULL) {
        posDiff = *(s32 *)(pTarget + 0x3C) - *(s32 *)(pEnemy + 0x3C);
        if (*(s16 *)(pTarget + 0x156) >= 0 && nearestDist < 0x5DC) {
            angleDiff = (posDiff + 0x1387) & 0xFFFF;
            if (angleDiff < 0x1B57) {
                *(s32 *)(pEnemy + 4) = 0x501;
                *(u8 **)(pEnemy + 0x1B4) = pTarget;
                attackFlags = (*(u16 *)(pEnemy + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(pEnemy + 0x154) = attackFlags;
                if (angleDiff < 0xBB7) {
                    *(u16 *)(pEnemy + 0x154) = (attackFlags & 0x1FFF) | 0x8000;
                }
                if ((u32)((posDiff + 0x1F3) & 0xFFFF) < 0x9C3) {
                    *(u16 *)(pEnemy + 0x154) = (*(u16 *)(pEnemy + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
