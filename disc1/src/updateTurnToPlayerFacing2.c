/* identical to updateTurnToPlayerFacing (matched), with its names changed by decompdecomp */
void turnAngleToward(void *, s16, s32);
s32 angleRemaining(void *, s16, s32);
extern s16 gPlayerFacingY[];

/**
 * Second copy of the per-frame facing update: when the actor is within 0x50 of the player's facing
 * angle it sets the word at +4 to 1 (turn finished); otherwise it turns toward that angle in steps of
 * 0xA0.
 */
void updateTurnToPlayerFacing2(void *pActor) {
    if (angleRemaining(pActor, gPlayerFacingY[0], 0x50) == 0) {
        *(s32 *)((u8 *)pActor + 4) = 1;
        return;
    }
    turnAngleToward(pActor, gPlayerFacingY[0], 0xA0);
}
