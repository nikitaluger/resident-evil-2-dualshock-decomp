/* identical to advanceAnimationFrame2 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8002959C (matched), with its names changed by decompdecomp */
u32 applyKanFrame(u32 arg0, u32 arg1, u32 *arg2, u32 arg3);

/**
 * Resolves the current animation sequence frame for the entity, stores the
 * frame data pointer on the entity, and applies the frame step. Uses reverse
 * frame indexing when the high flags bitfield is set.
 */
u32 advanceAnimationFrame(u8 *entity, u32 kan, u32 seq, u32 flags) {
    u32 *seqPtr;
    u32 frameCount;

    seqPtr = (u32 *)seq + entity[0x14C];
    frameCount = *seqPtr & 0xFFFF;
    if ((flags & 0xFFFF0000) != 0) {
        *(u32 **)(entity + 0x178) = seqPtr = (u32 *)(seq + (*seqPtr >> 16)) + (s32)(frameCount - entity[0x14D] - 1);
    } else {
        *(u32 **)(entity + 0x178) = seqPtr = (u32 *)(seq + (*seqPtr >> 16)) + entity[0x14D];
    }
    return applyKanFrame(kan, seq, seqPtr, flags);
}
