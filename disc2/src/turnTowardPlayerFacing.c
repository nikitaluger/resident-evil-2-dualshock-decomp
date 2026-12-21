/* identical to func_80064E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_800638D0 (matched), with its names changed by decompdecomp */
void stepTurnTowardAngle(void *, s16, s32);
s32 getTurnStepTowardAngle(void *, s16, s32);
extern s16 gPlayerCdirY[];

/**
 * Turns this enemy toward the player's facing angle: once the heading is within 0x50 of it the AI
 * routine word is set to 1, otherwise the heading is stepped by 0xA0 toward it this frame.
 */
void turnTowardPlayerFacing(void *pEm) {
    if (getTurnStepTowardAngle(pEm, gPlayerCdirY[0], 0x50) == 0) {
        *(s32 *)((u8 *)pEm + 4) = 1;
        return;
    }
    stepTurnTowardAngle(pEm, gPlayerCdirY[0], 0xA0);
}
