typedef struct {
    unsigned int Be_flg;
} ENEMY;

typedef struct {
    ENEMY **ppEnemy_end;
    unsigned char pad[0x1ADC];
    ENEMY *pEnemy[1];
} GLOBAL;

extern GLOBAL ppEnemyEnd;

int checkEntityOverlap(void *, ENEMY *, ENEMY *);

/**
 * Checks whether an entity overlaps any active enemy around a world position. It walks the enemy
 * pointer list, skips the entity itself and any enemy with the low active bit clear, and returns 1 on
 * the first hit box overlap, 0 when none overlaps.
 */
unsigned int checkEnemyOverlap(void *pPos, ENEMY *pSelf) {
    ENEMY *pOther;
    ENEMY **ppEnemy;

    if ((pSelf->Be_flg & 2) != 0) {
        return 0;
    }
    for (ppEnemy = ppEnemyEnd.pEnemy; ppEnemy != ppEnemyEnd.ppEnemy_end; ppEnemy++) {
        pOther = *ppEnemy;
        if ((pSelf != pOther) && ((pOther->Be_flg & 1) != 0) && (checkEntityOverlap(pPos, pSelf, pOther) != 0)) {
            return 1;
        }
    }
    return 0;
}
