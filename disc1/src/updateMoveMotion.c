void moveByFacingXZ(void *, s32, s32);
void updateMotionVelocity(void *, s32, s32, s32);
s32 updateMotionSequence(void *, s32, s32, s32);

/**
 * Per-frame move helper for an entity: when the requested move number changes it latches the move,
 * resets the frame counter and stores the blend frame count, then updates the per-frame motion speed,
 * advances the sequence frame with the blend weight and direction flag, and finally adds the speed to
 * the entity's facing-relative XZ position. Returns 1 when the sequence update reports the move
 * finished (position is not applied), otherwise 0.
 */
s32 updateMoveMotion(void *pEm, s32 moveNo, s32 hokan, s32 late) {
    if (*(u8 *)((u8 *)pEm + 0x14C) != moveNo) {
        *(u8 *)((u8 *)pEm + 0x14C) = moveNo;
        *(u8 *)((u8 *)pEm + 0x14D) = 0;
        *(u8 *)((u8 *)pEm + 0x14E) = hokan;
    }
    updateMotionVelocity(pEm, *(s32 *)((u8 *)pEm + 0x108), *(s32 *)((u8 *)pEm + 0x17C), 0);
    if (updateMotionSequence(pEm, *(s32 *)((u8 *)pEm + 0x108), *(s32 *)((u8 *)pEm + 0x17C), (0x1000U / (u32)(hokan + 1)) | (late << 0x10)) != 0) {
        return 1;
    }
    moveByFacingXZ(pEm, 0, 0);
    return 0;
}
