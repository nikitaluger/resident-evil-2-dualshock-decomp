s32 advanceAnimationFrame2(void *actor, s32 kan, s32 seq, s32 flags);

/**
 * Switches an actor to a motion sequence (resetting its frame counter and
 * storing the interpolation divisor) and advances the animation with the
 * given divisor and flags. Returns 1 when the animation has finished, 0 while
 * it continues.
 */
s32 setMotionAndAdvanceAnimation(void *actor, s32 motion, s32 interpDiv, s32 animFlags) {
    if (*(u8 *)((u8 *)actor + 0x14C) != motion) {
        *(u8 *)((u8 *)actor + 0x14C) = motion;
        *(u8 *)((u8 *)actor + 0x14D) = 0;
        *(u8 *)((u8 *)actor + 0x14E) = interpDiv;
    }
    return advanceAnimationFrame2(actor, *(s32 *)((u8 *)actor + 0x108), *(s32 *)((u8 *)actor + 0x17C), (0x1000U / (u32)(interpDiv + 1)) | (animFlags << 0x10)) != 0;
}
