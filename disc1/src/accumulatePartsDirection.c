typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x68];
    short cdirX;
    short cdirY;
    short cdirZ;
    unsigned char pad6E[0x94 - 0x6E];
    void *parent;
} PARTS_W;

typedef struct {
    unsigned char pad[0x74];
    short cdirX;
    short cdirY;
    short cdirZ;
    unsigned char pad7A[0x198 - 0x7A];
    void *pSinParts;
} ENEMY_WORK;

/**
 * Sums a direction over a part chain into pDir: starts from the enemy's own
 * Cdir, then adds the Cdir of each part while walking the parent links until
 * the enemy's root parts pointer is reached.
 */
void accumulatePartsDirection(ENEMY_WORK *pEnemy, PARTS_W *pPart, SVECTOR *pDir) {
    pDir->vx = pEnemy->cdirX;
    pDir->vy = pEnemy->cdirY;
    pDir->vz = pEnemy->cdirZ;
    for (;;) {
        pDir->vx += pPart->cdirX;
        pDir->vy += pPart->cdirY;
        pDir->vz += pPart->cdirZ;
        if (pPart == pEnemy->pSinParts) {
            break;
        }
        pPart = (PARTS_W *) pPart->parent;
    }
}
