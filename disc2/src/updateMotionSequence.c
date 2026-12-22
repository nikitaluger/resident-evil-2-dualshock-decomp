/* identical to func_80064D98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80062DCC (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Steps an actor's motion sequence through motion 0x70006: the first half (states 0/1) plays with
 * normal interpolation, state 2 skips to the second half (states 4/5) with late interpolation, and
 * state 6 marks the motion finished in the actor's routine word.
 */
void updateMotionSequence(u8 *entity, s32 kan, s32 seq) {
    switch (entity[6]) {
    case 0:
        *(s32 *)(entity + 0x14C) = 0x70006;
        entity[6] = 1;
        *(s32 *)(entity + 0x144) = 0;
    case 1:
        entity[6] += advanceAnimationFrame(entity, kan, seq, 0x200);
        break;
    case 2:
        entity[6] = 4;
        break;
    case 4:
        *(s32 *)(entity + 0x14C) = 0x70006;
        entity[6] = 5;
    case 5:
        entity[6] += advanceAnimationFrame(entity, kan, seq, 0x10200);
        break;
    case 6:
        *(s32 *)(entity + 4) = 1;
        break;
    }
}
