/* identical to func_80063930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 getTurnStepTowardAngle(void *, s32, s32);
void stepTurnTowardAngle(void *, s32, s32);
extern s16 gPlayerCdirY[];

/**
 * Turns the actor toward the angle opposite the player's facing: once the heading is within 0x50 of it
 * the AI routine word at +4 is set to 1, otherwise the heading is stepped by 0xA0 toward it this
 * frame.
 */
void turnAwayFromPlayerFacing(void *pEm) {
    if (getTurnStepTowardAngle(pEm, gPlayerCdirY[0] + 0x800, 0x50) == 0) {
        *(s32 *)((s8 *)pEm + 4) = 1;
        return;
    }
    stepTurnTowardAngle(pEm, gPlayerCdirY[0] + 0x800, 0xA0);
}
