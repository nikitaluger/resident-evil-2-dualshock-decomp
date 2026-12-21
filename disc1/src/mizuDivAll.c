typedef struct {
    /* 0x000 */ s32 flags;   /* bit 0: slot in use */
    /* 0x004 */ u8 pad04[4];
    /* 0x008 */ u8 id;      /* model/entity id */
} Ent;

extern void mizuDivMain(s32 pOwork, s32 sizeX, s32 sizeZ, Ent *pEntity);
extern u8 *gCurrentRoom;
extern Ent **ppEnemyEnd;
extern Ent pEnemy[];
extern Ent *gEnemy1Ptr;
extern Ent *pEnemy2[];

/**
 * Runs the water-surface subdivision (mizuDivMain) for every active target
 * entity: the first enemy-work slot, the second slot when enabled, the room's
 * object models whose Id is 2, and the room enemies in the pEnemy list up to
 * ppEnemyEnd. pOwork/sizeX/sizeZ are passed straight through.
 */
void mizuDivAll(s32 pOwork, s32 sizeX, s32 sizeZ) {
    Ent *pEnemyBase = pEnemy;
    Ent **ppEnemy;
    Ent *pEntity;

    Ent *pModelEnd;

    mizuDivMain(pOwork, sizeX, sizeZ, *(Ent **)pEnemyBase);
    if (gEnemy1Ptr->flags & 1) {
        mizuDivMain(pOwork, sizeX, sizeZ, gEnemy1Ptr);
    }
    pEntity = (Ent *)((u8 *)pEnemyBase + 0x510);
    pModelEnd = (Ent *)((u8 *)pEntity + ((u32)gCurrentRoom[2] * 0x1F8));
    if (pEntity < pModelEnd) {
        do {
            if ((pEntity->flags & 1) && (pEntity->id == 2)) {
                mizuDivMain(pOwork, sizeX, sizeZ, pEntity);
            }
            pEntity = (Ent *)((u8 *)pEntity + 0x1F8);
        } while (pEntity < pModelEnd);
    }
    ppEnemy = pEnemy2;
    if (ppEnemyEnd != pEnemy2) {
        do {
            pEntity = *ppEnemy;
            if (pEntity->flags & 1) {
                mizuDivMain(pOwork, sizeX, sizeZ, pEntity);
            }
            ppEnemy++;
        } while (ppEnemy != ppEnemyEnd);
    }
}
