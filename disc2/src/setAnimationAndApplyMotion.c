/* identical to setAnimationAndMoveActor in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to SetAnimAndApplyMotion (matched), with its names changed by decompdecomp */
void moveByFacingMatrix(void *, s32, s32);
void evalActorMotion(void *, s32, s32, s32);
s32 advanceAnimationFrame2(void *, s32, s32, s32);

/**
 * Switches an actor to a motion sequence (resetting its frame counter and storing the interpolation
 * divisor), evaluates the current keyframe, advances the animation with the given divisor and flags,
 * and moves the actor by its facing matrix. Returns 1 when the animation has finished, 0 while it
 * continues.
 */
s32 setAnimationAndApplyMotion(void *actor, s32 motion, s32 interpDiv, s32 animFlags) {
    if (*(u8 *)((u8 *)actor + 0x14C) != motion) {
        *(u8 *)((u8 *)actor + 0x14C) = motion;
        *(u8 *)((u8 *)actor + 0x14D) = 0;
        *(u8 *)((u8 *)actor + 0x14E) = interpDiv;
    }
    evalActorMotion(actor, *(s32 *)((u8 *)actor + 0x108), *(s32 *)((u8 *)actor + 0x17C), 0);
    if (advanceAnimationFrame2(actor, *(s32 *)((u8 *)actor + 0x108), *(s32 *)((u8 *)actor + 0x17C), (0x1000U / (u32)(interpDiv + 1)) | (animFlags << 0x10)) != 0) {
        return 1;
    }
    moveByFacingMatrix(actor, 0, 0);
    return 0;
}
