extern void *gCurrentRoom;
extern void *ppEnemyEnd;
extern s32 gGameStatusFlags;
extern s16 gPlayerSceHit;
extern s16 gPlayerLife[];
extern struct { void * value; } gEnemy1Ptr;
extern u8 gRoomObjects[];

void checkSceAot(void *, s32, s32);

/**
 * Runs the per-frame AOT trigger checks for every active entity: the player,
 * each enemy slot in the pointer list, the room object models and one special
 * object. For each entity the enable bit (word 0 & 1) is tested, the AOT hit
 * field at 0x10C is cleared and checkSceAot is called with the entity-class
 * mask (1 player, 2 enemy, 4 room object, 8 special). The player is checked
 * twice when a status flag asks for an "auto" pass. Does nothing while the
 * player's anchor word is negative.
 */
void checkSceAotAll(void) {
    s16 *pSce;
    s16 **ppSce;
    u8 *pObj;
    u8 *pObjEnd;

    pSce = gPlayerLife;
    if (*pSce >= 0) {
        gPlayerSceHit = 0;
        if (gGameStatusFlags & 0x200000) {
            checkSceAot(pSce - 0xAB, 1, 0x10);
        }
        checkSceAot(pSce - 0xAB, 1, 0);
        ppSce = (s16 **)(pSce + 0x67);
        while ((void *)ppSce != ppEnemyEnd) {
            pSce = *ppSce;
            do { if (*(s32 *)pSce & 1) {
                *(s16 *)((u8 *)pSce + 0x10C) = 0;
                checkSceAot(pSce, 2, 0);
            } } while (0);
            ppSce++;
        }
        pObj = gRoomObjects;
        pObjEnd = ((u8 *)gCurrentRoom)[2] * 0x1F8 + pObj;
        if (pObj < pObjEnd) {
            do {
                if (*(s32 *)pObj & 1) {
                    *(s16 *)(pObj + 0x10C) = 0;
                    checkSceAot(pObj, 4, 0);
                }
                pObj += 0x1F8;
            } while (pObj < pObjEnd);
        }
        if (*(s32 *)gEnemy1Ptr.value & 1) {
            *(s16 *)((u8 *)gEnemy1Ptr.value + 0x10C) = 0;
            checkSceAot(gEnemy1Ptr.value, 8, 0);
        }
    }
}
