/* identical to setAnimationAndMoveActor in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to SetAnimAndApplyMotion (matched), with its names changed by decompdecomp */
void moveActorByVelocity(void *, s32, s32);
void evalActorMotion(void *, s32, s32, s32);
s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Sets the entity animation ID, resets frame, and stores speed when the animation changes, then
 * computes motion delta, steps movement, and applies the local position delta. Returns 1 if movement
 * is blocked, else 0.
 */
s32 SetAnimAndApplyMotion(void *entity, s32 animId, s32 animSpeed, s32 moveParam) {
    if (*(u8 *)((u8 *)entity + 0x14C) != animId) {
        *(u8 *)((u8 *)entity + 0x14C) = animId;
        *(u8 *)((u8 *)entity + 0x14D) = 0;
        *(u8 *)((u8 *)entity + 0x14E) = animSpeed;
    }
    evalActorMotion(entity, *(s32 *)((u8 *)entity + 0x108), *(s32 *)((u8 *)entity + 0x17C), 0);
    if (advanceAnimationFrame(entity, *(s32 *)((u8 *)entity + 0x108), *(s32 *)((u8 *)entity + 0x17C), (0x1000U / (u32)(animSpeed + 1)) | (moveParam << 0x10)) != 0) {
        return 1;
    }
    moveActorByVelocity(entity, 0, 0);
    return 0;
}
