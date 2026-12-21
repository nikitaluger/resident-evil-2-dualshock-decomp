extern u8 *gNearEnemies;
extern u8 *pNearEnemy1;
extern u16 gNearEnemyDist1;

/**
 * Target selection for one enemy: when the enemy is idle, checks the two
 * nearest auto-aim enemies and, for a living, not-yet-targeted one, stores it
 * as the target, switches the AI routine to 0x501 and sets the target attitude
 * flag (0x2000 for the nearest attackable one, 0x4000 otherwise).
 */
void enemyAiSelectNearbyTarget(u8 *pEm) {
    u16 targetFlags;
    u8 *pTarget;

    pTarget = gNearEnemies;
    if (pEm[0x22A] == 0) {
        if ((pTarget != NULL) && (*(s16 *)(pTarget + 0x156) >= 0)) {
            targetFlags = *(u16 *)(pTarget + 0x10E);
            if (targetFlags & 0x2000) {
                if ((targetFlags & 1) && (*(s32 *)pTarget & 0x04000000)) {
                    *(s32 *)(pEm + 4) = 0x501;
                    *(void **)(pEm + 0x1B4) = pTarget;
                    *(u16 *)(pEm + 0x154) = (*(u16 *)(pEm + 0x154) & 0x1FFF) | 0x2000;
                }
                goto block_7;
            }
            goto block_11;
        }
block_7:
        pTarget = pNearEnemy1;
        targetFlags = gNearEnemyDist1;
        if ((pTarget != NULL) && (*(s16 *)(pTarget + 0x156) >= 0) && ((*(u16 *)(pTarget + 0x10E) & 0x2000) == 0) && (targetFlags < 0xBB8)) {
block_11:
            *(s32 *)(pEm + 4) = 0x501;
            *(void **)(pEm + 0x1B4) = pTarget;
            *(u16 *)(pEm + 0x154) = (*(u16 *)(pEm + 0x154) & 0x1FFF) | 0x4000;
        }
    }
}
