/* identical to func_80060FEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gNearestEnemy;
extern u8 *gNearestEnemy1;
extern u16 gTargetDistanceThreshold;

/* Selects a target enemy for the actor: picks the nearest valid enemy among
 * gNearestEnemy/gNearestEnemy1, sets it as the target, and marks target flags
 * on the actor based on vertical distance. */
void enemyAiSelectTargetEnemy(u8 *actor) {
    s32 temp_t0;
    s32 temp_v1;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_v1_2;
    u32 temp_a0_2;
    u8 *enemy;
    s32 diff;
    u16 distThreshold;

    enemy = gNearestEnemy;
    if (enemy != NULL) {
        diff = *(s32 *)(enemy + 0x3C) - *(s32 *)(actor + 0x3C);
        if ((*(s16 *)(enemy + 0x156) >= 0) && !(*(u16 *)(enemy + 0x10E) & 0x2000) && ((u32)((diff + 0x1387) & 0xFFFF) < 0x1B57U)) {
            *(s32 *)(actor + 4) = 0x501;
            *(u8 **)(actor + 0x1B4) = enemy;
            temp_a0 = (*(u16 *)(actor + 0x154) & 0x1FFF) | 0x4000;
            *(u16 *)(actor + 0x154) = temp_a0;
            temp_v1 = *(s32 *)(enemy + 0x3C) - *(s32 *)(actor + 0x3C);
            if ((u32)((temp_v1 + 0x1387) & 0xFFFF) < 0xBB7U) {
                *(u16 *)(actor + 0x154) = (temp_a0 & 0x1FFF) | 0x8000;
            }
            var_v0 = temp_v1 + 0x1F3;
            goto block_15;
        }
    }
    enemy = gNearestEnemy1;
    distThreshold = gTargetDistanceThreshold;
    if (enemy != NULL) {
        temp_t0 = *(s32 *)(enemy + 0x3C) - *(s32 *)(actor + 0x3C);
        if ((*(s16 *)(enemy + 0x156) >= 0) && !(*(u16 *)(enemy + 0x10E) & 0x2000) && (distThreshold < 0x7D0U)) {
            temp_a0_2 = (temp_t0 + 0x1387) & 0xFFFF;
            if (temp_a0_2 < 0x1B57U) {
                *(s32 *)(actor + 4) = 0x501;
                *(u8 **)(actor + 0x1B4) = enemy;
                temp_v1_2 = (*(u16 *)(actor + 0x154) & 0x1FFF) | 0x4000;
                *(u16 *)(actor + 0x154) = temp_v1_2;
                if (temp_a0_2 < 0xBB7U) {
                    *(u16 *)(actor + 0x154) = (temp_v1_2 & 0x1FFF) | 0x8000;
                }
                var_v0 = temp_t0 + 0x1F3;
block_15:
                if ((u32)(var_v0 & 0xFFFF) < 0x9C3U) {
                    *(u16 *)(actor + 0x154) = (*(u16 *)(actor + 0x154) & 0x1FFF) | 0x2000;
                }
            }
        }
    }
}
