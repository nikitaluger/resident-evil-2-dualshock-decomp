/* identical to setMotionAndAdvanceAnimation in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to SetAnimationAndAdvanceFrame (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame();

/**
 * Sets the entity animation if it changed (resetting frame and speed), then advances the animation
 * frame. Returns nonzero when the frame step advances.
 */
s32 SetAnimationAndAdvanceFrame(void *entity, s32 animId, s32 speed, s32 flags) {
    if (*(u8 *)((u8 *)entity + 0x14C) != animId) {
        *(u8 *)((u8 *)entity + 0x14C) = animId;
        *(u8 *)((u8 *)entity + 0x14D) = 0;
        *(u8 *)((u8 *)entity + 0x14E) = speed;
    }
    return advanceAnimationFrame(entity, *(s32 *)((u8 *)entity + 0x108), *(s32 *)((u8 *)entity + 0x17C), (0x1000U / (u32)(speed + 1)) | (flags << 0x10)) != 0;
}
