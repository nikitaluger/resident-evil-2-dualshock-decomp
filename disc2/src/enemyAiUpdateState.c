/* identical to func_800613C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gEnemyAiIndex[];
extern void (*gEnemyAiTargetHandlers[])(u8 *, s32);
extern u8 gEspHitFlags;
extern u8 *gNearestEnemy;

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);

/**
 * Per-frame enemy AI update: refreshes the actor's threat level, dispatches the AI routine selected
 * for the nearest enemy, then picks a walk or run action from the turn direction and the distance to
 * the player.
 */
void enemyAiUpdateState(u8 *pEnemy) {
    s32 turnDir;
    s32 level;
    s32 action;
    u16 dist;
    u8 *pNearest;

    pNearest = gNearestEnemy;
    if (pEnemy[6] == 0) {
        *(s8 *)(pEnemy + 0x151) = 0;
        level = (*(s16 *)(pEnemy + 0x156) << 0xC) / *(s16 *)(pEnemy + 0x162);
        if (gEspHitFlags & 1) {
            *(s8 *)(pEnemy + 0x151) = 1;
        }
        if (level < 0x7D0) {
            *(s8 *)(pEnemy + 0x151) = 1;
        }
        if (level < 0x320) {
            *(s8 *)(pEnemy + 0x151) = 2;
        }
    }
    if (pNearest != NULL) {
        gEnemyAiTargetHandlers[gEnemyAiIndex[pNearest[8]]](pEnemy, *(u16 *)(pEnemy + 0x10E));
    }
    turnDir = getTurnDirection(pEnemy, *(s16 *)(pEnemy + 0x218), *(s16 *)(pEnemy + 0x21A), 0x400);
    dist = *(u16 *)(pEnemy + 0x21E);
    if (dist >= 0xBB9U) {
        action = 0xC01;
        if (turnDir == 0) {
            action = 0x101;
        }
        *(s32 *)(pEnemy + 4) = action;
    } else if (dist >= 0x1771U) {
        action = 0xD01;
        if (turnDir == 0) {
            action = 0x201;
        }
        *(s32 *)(pEnemy + 4) = action;
    }
}
