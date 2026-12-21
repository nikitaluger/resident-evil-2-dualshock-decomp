extern u8 *gNearEnemies[];
extern u8 *pPlayerEnemy;

/**
 * Picks an alternative target from the three nearby-enemy slots: returns the last nearby enemy that is
 * neither the excluded target nor the player, otherwise the player if one was among them, otherwise
 * NULL.
 */
u32 enemyPickOtherTarget(u8 *pEnemy, u8 *pExclude) {
    u32 foundPlayer;
    u8 *pNear;
    u8 **ppNear;
    s32 idx;
    u8 *pTarget;
    u8 **ppPlayer;

    foundPlayer = 0;
    pTarget = NULL;
    idx = 2;
    ppPlayer = &pPlayerEnemy;
    ppNear = gNearEnemies;
    do {
        pNear = *ppNear;
        if (pNear != NULL) {
            if (*ppPlayer == pNear) {
                ppNear++;
                foundPlayer = 1;
                continue;
            } else if (pExclude != pNear) {
                pTarget = pNear;
            }
        }
        ppNear++;
    } while (idx-- != 0);
    if (pTarget != NULL) {
        return (u32)pTarget;
    }
    if (foundPlayer != 0) {
        return (u32)pPlayerEnemy;
    }
    return 0;
}
