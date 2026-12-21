/* identical to func_80060E08 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gNearestEnemy;
extern u8 *gNearestEnemy1;
extern u16 gTargetDistanceThreshold;

/**
 * Selects the nearest eligible enemy as the player's aim target when the player is not already in a
 * blocking state, setting the target pointer, action state, and aim flags.
 */
void selectPlayerAimTarget(u8 *actor) {
    u16 flags;
    u8 *enemy;

    enemy = gNearestEnemy;
    if (actor[0x22A] == 0) {
        if ((enemy != NULL) && (*(s16 *)(enemy + 0x156) >= 0)) {
            flags = *(u16 *)(enemy + 0x10E);
            if (flags & 0x2000) {
                if ((flags & 1) && (*(s32 *)enemy & 0x04000000)) {
                    *(s32 *)(actor + 4) = 0x501;
                    *(void **)(actor + 0x1B4) = enemy;
                    *(u16 *)(actor + 0x154) = (*(u16 *)(actor + 0x154) & 0x1FFF) | 0x2000;
                }
                goto block_7;
            }
            goto block_11;
        }
block_7:
        enemy = gNearestEnemy1;
        flags = gTargetDistanceThreshold;
        if ((enemy != NULL) && (*(s16 *)(enemy + 0x156) >= 0) && ((*(u16 *)(enemy + 0x10E) & 0x2000) == 0) && (flags < 0xBB8)) {
block_11:
            *(s32 *)(actor + 4) = 0x501;
            *(void **)(actor + 0x1B4) = enemy;
            *(u16 *)(actor + 0x154) = (*(u16 *)(actor + 0x154) & 0x1FFF) | 0x4000;
        }
    }
}
