extern u8 *gNearEnemies;
extern u16 gNearEnemyDist;
u8 *enemyPickNearestTarget(u8 *arg0);
u32 enemyPickOtherTarget(u8 *arg0, u8 *arg1);

/**
 * Tries to acquire a nearby enemy target for an attack. When action 0xA is requested it picks the
 * nearest target (falling back to another if the nearest is invalid), then if the target is alive
 * and close enough it sets routine 0x501 and encodes the relative-position window into status flags.
 */
void enemyAiTryStartAttack(u8 *self, s32 action) {
    u8 *target;
    s32 actionType;
    u16 nearDist;
    s32 posDiff;
    u32 rangeOffset;
    u16 statusFlags;

    target = gNearEnemies;
    actionType = action & 0xF;
    nearDist = gNearEnemyDist;
    if (actionType == 0xA) {
        target = enemyPickNearestTarget(self);
        if (target != NULL) {
            if (*(s16 *)(target + 0x156) < 0) {
                target = (u8 *)enemyPickOtherTarget(self, target);
            }
        }
    }
    if (target != NULL) {
        posDiff = *(s32 *)(target + 0x3C) - *(s32 *)(self + 0x3C);
        if (*(s16 *)(target + 0x156) >= 0 && nearDist < 0x5DC) {
            rangeOffset = (posDiff + 0x1387) & 0xFFFF;
            if (rangeOffset < 0x1B57) {
                *(s32 *)(self + 4) = 0x501;
                *(u8 **)(self + 0x1B4) = target;
                statusFlags = (*(u16 *)(self + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(self + 0x154) = statusFlags;
                if (rangeOffset < 0xBB7) {
                    *(u16 *)(self + 0x154) = (statusFlags & 0x1FFF) | 0x8000;
                }
                if ((u32)((posDiff + 0x1F3) & 0xFFFF) < 0x9C3) {
                    *(u16 *)(self + 0x154) = (*(u16 *)(self + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
