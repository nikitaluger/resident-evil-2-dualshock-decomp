typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x106 - 4];
    unsigned char nFloor;
    unsigned char pad107[0x1F8 - 0x107];
} OM_WORK;

typedef struct {
    unsigned char pad[0x106];
    unsigned char nFloor;
    unsigned char pad107[0x1E4 - 0x107];
    void *pOn_om;
} ENEMY_WORK;

extern OM_WORK gRoomObjects[];
extern OM_WORK *gRoomObjectsEnd;

int isTargetInAttackBox(ENEMY_WORK *, OM_WORK *);

/**
 * Scans the active room objects for one that is active (flag bits 0x101), stands on the same floor as
 * the enemy, is not the object the enemy is already on, and lies inside the enemy's attack box.
 * Returns the first match, or 0 if none.
 */
OM_WORK *findAttackTarget(ENEMY_WORK *pEnemy) {
    OM_WORK *pObj;

    for (pObj = gRoomObjects; pObj < gRoomObjectsEnd; pObj++) {
        if (((pObj->Be_flg & 0x101) == 0x101) && (pEnemy->nFloor == pObj->nFloor) && (pEnemy->pOn_om != pObj) && (isTargetInAttackBox(pEnemy, pObj) != 0)) {
            return pObj;
        }
    }
    return 0;
}
