/* identical to func_80062C4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(void *, s32, s32, s32);

/**
 * Plays an enemy movement animation sequence. Initializes the sequence on first entry, then advances
 * frames until complete and transitions the entity to the next state with a cooldown timer.
 */
void playEnemyMoveSequence(void *entity, s32 kan, s32 seq) {
    if (*(u8 *)((s8 *)entity + 7) == 0) {
        *(u8 *)((s8 *)entity + 7) = 1;
        *(s32 *)((s8 *)entity + 0x14C) = 0xF0109;
    }
    if (advanceAnimationFrame(entity, kan, seq, 0x10100) != 0) {
        *(s32 *)((s8 *)entity + 4) = 1;
        *(s8 *)((s8 *)entity + 0x22A) = 0x1E;
        *(u8 *)((s8 *)entity + 0x1C0) &= 0xED;
    }
}
