extern void *gNearEnemies;
extern u16 gNearEnemyDist;
extern s16 D_800CFD3C;
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

/**
 * Enemy AI decision step: ticks the action timer, picks the next AI routine (0xB01 or 0xD01) from the
 * distance to the target and the shared AI counter, then turns the enemy toward the nearest enemy or
 * its steering target.
 */
void updateEnemyAiRoutine(u8 *pWork) {
    s16 actTimer;
    s32 turnStep;
    s32 tgtX;
    s32 tgtZ;
    u16 distToTgt;
    u16 nearDist;
    void *pNear;

    pNear = gNearEnemies;
    nearDist = gNearEnemyDist;
    if (pWork[6] == 0) {
        *(s16 *)(pWork + 0x158) = 0x3C;
    }
    actTimer = *(s16 *)(pWork + 0x158);
    if (actTimer != 0) {
        *(s16 *)(pWork + 0x158) = actTimer - 1;
    }
    distToTgt = *(u16 *)(pWork + 0x21E);
    if (distToTgt < 0xC8U) {
        *(s32 *)(pWork + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(pWork + 0x158) < 0x1E) && (distToTgt >= 0x3E9U)) {
        *(s32 *)(pWork + 4) = 0xD01;
        return;
    }
    if ((*(u16 *)(pWork + 0x21E) >= 0x2BDU) && (D_800CFD3C >= 0x65)) {
        *(s32 *)(pWork + 4) = 0xD01;
    }
    if (*(s16 *)(pWork + 0x158) == 0) {
        *(s32 *)(pWork + 4) = 0xD01;
    }
    if ((nearDist < 0x5DC) && ((*(s32 *)(pWork + 0x110) & 1) == 0)) {
        turnStep = 0x30;
        tgtX = *(s32 *)((u8 *)pNear + 0x38);
        tgtZ = *(s32 *)(pWork + 0x40);
        turnTowardPoint(pWork, tgtX, tgtZ, turnStep);
    } else {
        tgtX = *(s16 *)(pWork + 0x1C4);
        tgtZ = *(s16 *)(pWork + 0x1C6);
        turnStep = -0x30;
        turnTowardPoint(pWork, tgtX, tgtZ, turnStep);
    }
}
