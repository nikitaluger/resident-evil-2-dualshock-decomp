extern u16 Room_player_flg[];

void turnAngleToward(u8 *arg0, s16 arg1, s16 arg2);
s32 angleRemaining(void *pEm, s32 Dir, s32 Add_dir);
u32 updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);

/**
 * Advances the player's climb turn: if the remaining turn angle is zero it reports the turn finished;
 * otherwise it turns toward the target angle, plays a footstep sound and sets the player flag when the
 * current motion frame asks for one, and steps the motion sequence. Returns 1 when the turn is done
 * and 0 while it continues.
 */
s32 updateClimbTurnAngle(u8 *pPlayer, s32 arg1, s32 arg2) {
    s32 frameWord;

    if (angleRemaining(pPlayer, *(s16 *)(pPlayer + 0x1C4), 0x80) == 0) {
        return 1;
    }
    turnAngleToward(pPlayer, *(s16 *)(pPlayer + 0x1C4), *(s16 *)(pPlayer + 0x1C6));
    frameWord = *(*(s32 **)(pPlayer + 0x178));
    if (frameWord & 0x4000) {
        playFootstepSE(0, (((u32)(frameWord & 0x2000) >> 0xD) * 3) + 4, pPlayer);
        Room_player_flg[0] |= 2;
    }
    updateMotionSequence(pPlayer, arg1, arg2, 0x200);
    return 0;
}
