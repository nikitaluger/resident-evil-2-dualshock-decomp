/* identical to func_80062CC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Steps an actor's motion sequence animation: on first entry it marks the sequence started and sets
 * the sequence offset at +0x14C to 0x70010, then advances one animation frame and, once the sequence
 * reports completion, sets the state word at +6 to 1.
 */
void updateActorMotionSequence(void *entity, s32 kan, s32 seq) {
    if (*(u8 *)((u8 *)entity + 7) == 0) {
        *(u8 *)((u8 *)entity + 7) = 1;
        *(s32 *)((u8 *)entity + 0x14C) = 0x70010;
    }
    if (advanceAnimationFrame(entity, kan, seq, 0x200) != 0) {
        *(s16 *)((u8 *)entity + 6) = 1;
    }
}
