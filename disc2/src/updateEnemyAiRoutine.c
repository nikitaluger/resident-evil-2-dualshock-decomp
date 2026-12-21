/* identical to func_800639A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gNearestEnemy;
extern u16 gNearestEnemyDist;
extern s16 D_800CFCF4;
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

/**
 * Per-frame enemy AI routine: it keeps a short countdown and picks the next action from the distance
 * to its aim point, switching to action 0xB01 when the target is very close and to 0xD01 when it is
 * far or the countdown expires. Otherwise it turns toward the nearest visible enemy when one is close,
 * or back toward its own target point.
 */
void updateEnemyAiRoutine(u8 *pWork) {
    s16 turnTimer;
    s32 addDir;
    s32 targetX;
    s32 targetZ;
    u16 dist;
    u16 nearestDist;
    void *pNearest;

    pNearest = gNearestEnemy;
    nearestDist = gNearestEnemyDist;
    if (pWork[6] == 0) {
        *(s16 *)(pWork + 0x158) = 0x3C;
    }
    turnTimer = *(s16 *)(pWork + 0x158);
    if (turnTimer != 0) {
        *(s16 *)(pWork + 0x158) = turnTimer - 1;
    }
    dist = *(u16 *)(pWork + 0x21E);
    if (dist < 0xC8U) {
        *(s32 *)(pWork + 4) = 0xB01;
        return;
    }
    if ((*(s16 *)(pWork + 0x158) < 0x1E) && (dist >= 0x3E9U)) {
        *(s32 *)(pWork + 4) = 0xD01;
        return;
    }
    if ((*(u16 *)(pWork + 0x21E) >= 0x2BDU) && (D_800CFCF4 >= 0x65)) {
        *(s32 *)(pWork + 4) = 0xD01;
    }
    if (*(s16 *)(pWork + 0x158) == 0) {
        *(s32 *)(pWork + 4) = 0xD01;
    }
    if ((nearestDist < 0x5DC) && ((*(s32 *)(pWork + 0x110) & 1) == 0)) {
        addDir = 0x30;
        targetX = *(s32 *)((u8 *)pNearest + 0x38);
        targetZ = *(s32 *)(pWork + 0x40);
        turnTowardPoint(pWork, targetX, targetZ, addDir);
    } else {
        targetX = *(s16 *)(pWork + 0x1C4);
        targetZ = *(s16 *)(pWork + 0x1C6);
        addDir = -0x30;
        turnTowardPoint(pWork, targetX, targetZ, addDir);
    }
}
