/* identical to func_80064E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800638D0 (matched), with its names changed by decompdecomp */
void stepTurnTowardAngle(void *, s16, s32);
s32 getTurnStepTowardAngle(void *, s16, s32);
extern s16 gPlayerCdirY[];

/**
 * Turns the enemy toward the player's facing direction; advances the enemy routine to 1 once aligned.
 */
void turnEnemyTowardPlayerFacing(void *enemy) {
    if (getTurnStepTowardAngle(enemy, gPlayerCdirY[0], 0x50) == 0) {
        *(s32 *)((u8 *)enemy + 4) = 1;
        return;
    }
    stepTurnTowardAngle(enemy, gPlayerCdirY[0], 0xA0);
}
