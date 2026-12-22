u32 updateEnemySkeleton(u32 kan, u32 seq, u32 *pSeq, u32 flags);

/**
 * Resolves the current animation sequence frame for the entity, stores the
 * frame data pointer on the entity, and unpacks that frame into the enemy
 * skeleton. Uses reverse frame indexing when the high flags bitfield is set.
 */
u32 advanceAnimationFrame2(u8 *entity, u32 kan, u32 seq, u32 flags) {
    u32 *seqPtr;
    u32 frameCount;

    seqPtr = (u32 *)seq + entity[0x14C];
    frameCount = *seqPtr & 0xFFFF;
    if ((flags & 0xFFFF0000) != 0) {
        *(u32 **)(entity + 0x178) = seqPtr = (u32 *)(seq + (*seqPtr >> 16)) + (s32)(frameCount - entity[0x14D] - 1);
    } else {
        *(u32 **)(entity + 0x178) = seqPtr = (u32 *)(seq + (*seqPtr >> 16)) + entity[0x14D];
    }
    return updateEnemySkeleton(kan, seq, seqPtr, flags);
}
