extern u16 Room_player_flg[];
s32 SquareRoot0(s32 arg0);
void moveByFacingXZ(void *arg0, s32 arg1);
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s32 Add_dir);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Moves the player one step of a ledge climb: turns toward the ledge target, applies facing-based
 * movement, plays the footstep sound the current motion frame asks for, advances the motion sequence,
 * and returns whether the player is now within 100 units of the ledge target.
 */
s32 updateClimbMove(u8 *pWork, s32 kanData, s32 motionData) {
    s32 motionFlags;
    s32 dx;
    s32 dz;

    turnTowardPoint(pWork, *(s16 *)(pWork + 0x1C4), *(s16 *)(pWork + 0x1C6), (1 - (((u16)*(u16 *)(pWork + 0x144) >> 0xF) * 2)) * *(s16 *)(pWork + 0x1D4));
    moveByFacingXZ(pWork, 0);
    motionFlags = *(*(s32 **)(pWork + 0x178));
    if (motionFlags & 0x4000) {
        if (pWork[5] == 5) {
            playFootstepSE(1, (((u32)(motionFlags & 0x2000) >> 0xD) * 3) + 4, pWork);
            Room_player_flg[0] |= 4;
        } else {
            playFootstepSE(0, (((u32)(motionFlags & 0x2000) >> 0xD) * 3) + 4, pWork);
            Room_player_flg[0] |= 2;
        }
    }
    updateMotionSequence(pWork, kanData, motionData, 0x200);
    dx = *(s32 *)(pWork + 0x38) - *(s16 *)(pWork + 0x1C4);
    dz = *(s32 *)(pWork + 0x40) - *(s16 *)(pWork + 0x1C6);
    return SquareRoot0((dx * dx) + (dz * dz)) < 0x64;
}
