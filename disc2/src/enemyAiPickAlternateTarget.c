/* identical to func_80065B18 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gNearestEnemy[];
extern u8 *gPlayerPtr;

/* Picks an alternate enemy target: scans up to 2 nearest enemies, skipping NULL, the player pointer (gPlayerPtr), and pYo; returns the first valid alternate, or gPlayerPtr if the player was among the nearest, else 0. */ u32 enemyAiPickAlternateTarget(u8 *pEnemy, u8 *pExclude) {
    u32 foundPlayer;
    u8 *pNear;
    u8 **ppNear;
    s32 i;
    u8 *pAlt;
    u8 **ppPlayer;

    foundPlayer = 0;
    pAlt = NULL;
    i = 2;
    ppPlayer = &gPlayerPtr;
    ppNear = gNearestEnemy;
    do {
        pNear = *ppNear;
        if (pNear != NULL) {
            if (*ppPlayer == pNear) {
                ppNear++;
                foundPlayer = 1;
                continue;
            } else if (pExclude != pNear) {
                pAlt = pNear;
            }
        }
        ppNear++;
    } while (i-- != 0);
    if (pAlt != NULL) {
        return (u32)pAlt;
    }
    if (foundPlayer != 0) {
        return (u32)gPlayerPtr;
    }
    return 0;
}
