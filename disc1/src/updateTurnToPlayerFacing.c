void turnAngleToward(void *, s16, s32);
s32 angleRemaining(void *, s16, s32);
extern s16 gPlayerFacingY[];

/**
 * Per-frame facing update: when the actor is already within 0x50 of the player's facing angle it marks
 * the turn finished by setting the word at +4 to 1; otherwise it turns toward that angle in steps of
 * 0xA0.
 */
void updateTurnToPlayerFacing(void *pActor) {
    if (angleRemaining(pActor, gPlayerFacingY[0], 0x50) == 0) {
        *(s32 *)((u8 *)pActor + 4) = 1;
        return;
    }
    turnAngleToward(pActor, gPlayerFacingY[0], 0xA0);
}
