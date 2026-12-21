extern u8 *gNearEnemies;
extern u8 *pNearEnemy1;
extern u16 gNearEnemyDist1;

/**
 * Enemy AI target selection: checks the nearby actor pointers in turn and, when one is alive, eligible
 * and within the X-distance window, stores it as this enemy's target, switches the AI routine to 0x501
 * and raises target flags 0x4000/0x8000/0x2000 for the closer distance bands.
 */
void enemyAiPickNearbyTarget(u8 *pEm) {
    s32 dx2;
    s32 dx;
    s32 dxOffset;
    u16 targetFlags;
    u16 targetFlags2;
    u32 dxMasked;
    u8 *pTarget;
    s32 dxTarget;
    u16 nearDist;

    pTarget = gNearEnemies;
    if (pTarget != NULL) {
        dxTarget = *(s32 *)(pTarget + 0x3C) - *(s32 *)(pEm + 0x3C);
        if ((*(s16 *)(pTarget + 0x156) >= 0) && !(*(u16 *)(pTarget + 0x10E) & 0x2000) && ((u32)((dxTarget + 0x1387) & 0xFFFF) < 0x1B57U)) {
            *(s32 *)(pEm + 4) = 0x501;
            *(u8 **)(pEm + 0x1B4) = pTarget;
            targetFlags = (*(u16 *)(pEm + 0x154) & 0x1FFF) | 0x4000;
            *(u16 *)(pEm + 0x154) = targetFlags;
            dx = *(s32 *)(pTarget + 0x3C) - *(s32 *)(pEm + 0x3C);
            if ((u32)((dx + 0x1387) & 0xFFFF) < 0xBB7U) {
                *(u16 *)(pEm + 0x154) = (targetFlags & 0x1FFF) | 0x8000;
            }
            dxOffset = dx + 0x1F3;
            goto block_15;
        }
    }
    pTarget = pNearEnemy1;
    nearDist = gNearEnemyDist1;
    if (pTarget != NULL) {
        dx2 = *(s32 *)(pTarget + 0x3C) - *(s32 *)(pEm + 0x3C);
        if ((*(s16 *)(pTarget + 0x156) >= 0) && !(*(u16 *)(pTarget + 0x10E) & 0x2000) && (nearDist < 0x7D0U)) {
            dxMasked = (dx2 + 0x1387) & 0xFFFF;
            if (dxMasked < 0x1B57U) {
                *(s32 *)(pEm + 4) = 0x501;
                *(u8 **)(pEm + 0x1B4) = pTarget;
                targetFlags2 = (*(u16 *)(pEm + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(pEm + 0x154) = targetFlags2;
                if (dxMasked < 0xBB7U) {
                    *(u16 *)(pEm + 0x154) = (targetFlags2 & 0x1FFF) | 0x8000;
                }
                dxOffset = dx2 + 0x1F3;
block_15:
                if ((u32)(dxOffset & 0xFFFF) < 0x9C3U) {
                    *(u16 *)(pEm + 0x154) = (*(u16 *)(pEm + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
