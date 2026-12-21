/* identical to func_80037EAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern OM_WORK gObjectModelWork[];
extern OM_WORK *g_objModelWorkTop;

int isTargetInAttackBox(ENEMY_WORK *, OM_WORK *);

/**
 * Finds an enabled climbable object model on the same floor within the actor's attack box, excluding
 * the object the actor is standing on.
 */
OM_WORK *findClimbableObject(ENEMY_WORK *pActor) {
    OM_WORK *pObj;

    for (pObj = gObjectModelWork; pObj < g_objModelWorkTop; pObj++) {
        if (((pObj->Be_flg & 0x101) == 0x101) && (pActor->nFloor == pObj->nFloor) && (pActor->pOn_om != pObj) && (isTargetInAttackBox(pActor, pObj) != 0)) {
            return pObj;
        }
    }
    return 0;
}
