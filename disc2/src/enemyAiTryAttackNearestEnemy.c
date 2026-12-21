/* identical to func_80061654 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gNearestEnemy;
extern u16 gNearestEnemyDist;

/**
 * Checks the nearest enemy's distance and vertical offset and, when viable, sets the enemy into an
 * attack state targeting it with range-based attack flags.
 */
void enemyAiTryAttackNearestEnemy(u8 *enemy) {
    s32 yDelta;
    u16 flags;
    u32 rangeCheck;
    u16 dist;

    dist = gNearestEnemyDist;
    if (gNearestEnemy != NULL) {
        yDelta = *(s32 *)((u8 *)gNearestEnemy + 0x3C) - *(s32 *)(enemy + 0x3C);
        if ((*(s16 *)((u8 *)gNearestEnemy + 0x156) >= 0) && ((*(u16 *)((u8 *)gNearestEnemy + 0x10E) & 0x2000) == 0) && (dist < 0x9C4)) {
            rangeCheck = (yDelta + 0x1387) & 0xFFFF;
            if (rangeCheck < 0x1B57U) {
                *(s32 *)(enemy + 4) = 0x501;
                *(void **)(enemy + 0x1B4) = gNearestEnemy;
                flags = (*(u16 *)(enemy + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(enemy + 0x154) = flags;
                if (rangeCheck < 0xBB7U) {
                    *(u16 *)(enemy + 0x154) = (flags & 0x1FFF) | 0x8000;
                }
                if ((u32)((yDelta + 0x1F3) & 0xFFFF) < 0x9C3U) {
                    *(u16 *)(enemy + 0x154) = (*(u16 *)(enemy + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
