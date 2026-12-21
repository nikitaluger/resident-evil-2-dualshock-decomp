/* identical to updateMoveMotion (matched), with its names changed by decompdecomp */
void moveByFacingXZ(void *, s32, s32);
void updateMotionVelocity(void *, s32, s32, s32);
s32 updateJointSequence(void *, s32, s32, s32);

/**
 * Per-frame move helper combining the joint sequence advance with the XZ position update: latches a
 * changed move number (resetting the frame counter and storing the blend frame count), updates the
 * per-frame motion speed, advances the sequence with the joint mover using the blend weight and
 * direction flag, and adds the speed to the entity's facing-relative XZ position. Returns 1 when the
 * sequence update reports the move finished, otherwise 0.
 */
s32 updateMoveMotionJointXZ(void *pEm, s32 moveNo, s32 hokan, s32 late) {
    if (*(u8 *)((u8 *)pEm + 0x14C) != moveNo) {
        *(u8 *)((u8 *)pEm + 0x14C) = moveNo;
        *(u8 *)((u8 *)pEm + 0x14D) = 0;
        *(u8 *)((u8 *)pEm + 0x14E) = hokan;
    }
    updateMotionVelocity(pEm, *(s32 *)((u8 *)pEm + 0x108), *(s32 *)((u8 *)pEm + 0x17C), 0);
    if (updateJointSequence(pEm, *(s32 *)((u8 *)pEm + 0x108), *(s32 *)((u8 *)pEm + 0x17C), (0x1000U / (u32)(hokan + 1)) | (late << 0x10)) != 0) {
        return 1;
    }
    moveByFacingXZ(pEm, 0, 0);
    return 0;
}
