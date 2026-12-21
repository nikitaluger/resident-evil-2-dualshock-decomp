void enemyRootCheck(void *arg0, s32 *arg1, s32 arg2, s32 arg3);
void updatePlayerFootMatrix(void *arg0, s32 arg1, s32 arg2);
extern void (*gPlayerActionTable[])(void *, s32, s32);

/**
 * Per-frame dispatcher for the player's current action. While the player is in
 * the low motion range it refreshes the entity type/root-check flags and runs a
 * root-position check; for motions 0x10-0x1F it feeds the handler the player's
 * own animation bank and sequence. It then calls the current handler from
 * gPlayerActionTable and updates the foot matrices requested by the action flags.
 */
void updatePlayerRoutine(void *pPlayer, s32 kan, s32 seq) {
    s32 rootDest[3];
    s32 curKan;
    s32 curSeq;
    u16 toggledFlags;
    u16 typeFlags;
    u16 actionFlags;

    curKan = kan;
    curSeq = seq;
    if (*(u8 *)((u8 *)pPlayer + 8) < 0x10U) {
        typeFlags = *(u16 *)((u8 *)pPlayer + 0x10E);
        if (!(typeFlags & 0x4000)) {
            *(u16 *)((u8 *)pPlayer + 0x10E) = typeFlags | 0x5000;
        }
        if (!(*(u16 *)((u8 *)pPlayer + 0x10E) & 0x1000)) {
            rootDest[0] = *(s16 *)((u8 *)pPlayer + 0x1D8);
            rootDest[2] = *(s16 *)((u8 *)pPlayer + 0x1DA);
            rootDest[1] = 0;
            enemyRootCheck(pPlayer, rootDest, 0, 0);
        }
    }
    if ((u32)(*(u8 *)((u8 *)pPlayer + 8) - 0x10) < 0x10U) {
        curKan = *(s32 *)((u8 *)pPlayer + 0x108);
        curSeq = *(s32 *)((u8 *)pPlayer + 0x17C);
    }
    actionFlags = *(u16 *)((u8 *)pPlayer + 0x1CC);
    if (!(actionFlags & 0x10)) {
        gPlayerActionTable[*(u8 *)((u8 *)pPlayer + 5)](pPlayer, curKan, curSeq);
    } else if (!(actionFlags & 0x20)) {
        gPlayerActionTable[*(u8 *)((u8 *)pPlayer + 5)](pPlayer, curKan, curSeq);
    }
    toggledFlags = *(u16 *)((u8 *)pPlayer + 0x1CC) ^ 0x20;
    *(u16 *)((u8 *)pPlayer + 0x1CC) = toggledFlags;
    if (toggledFlags & 1) {
        updatePlayerFootMatrix(pPlayer, 0, 0);
    }
    if (*(u16 *)((u8 *)pPlayer + 0x1CC) & 2) {
        updatePlayerFootMatrix(pPlayer, 0, 1);
    }
}
