extern u16 Room_player_flg[];
s32 getTurnDirection(u8 *pWork, s32 vecX, s32 vecZ, s16 addDir);
void turnTowardPoint(u8 *pWork, s32 vecX, s32 vecZ, s32 addDir);
void playFootstepSE(s32 type, s32 seId, u8 *pWork);
void updateMotionSequence(u8 *pWork, s32 kanData, s32 motionData, s32 flags);

/**
 * Turns the player toward the ledge during a climb. Once the facing test
 * reports alignment it returns 1; otherwise it turns the player, plays the
 * footstep sound requested by the current motion frame, advances the motion
 * sequence and returns 0.
 */
s32 updateClimbTurn(u8 *pWork, s32 kanData, s32 motionData) {
    s32 motionFlags;

    if (getTurnDirection(pWork, *(s16 *)(pWork + 0x1C4), *(s16 *)(pWork + 0x1C6), 0x15E) == 0) {
        return 1;
    }
    turnTowardPoint(pWork, *(s16 *)(pWork + 0x1C4), *(s16 *)(pWork + 0x1C6), *(s16 *)(pWork + 0x1D4));
    motionFlags = *(*(s32 **)(pWork + 0x178));
    if (motionFlags & 0x4000) {
        playFootstepSE(0, (((u32)(motionFlags & 0x2000) >> 0xD) * 3) + 4, pWork);
        Room_player_flg[0] |= 2;
    }
    updateMotionSequence(pWork, kanData, motionData, 0x200);
    return 0;
}
