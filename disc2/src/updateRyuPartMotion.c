/* identical to updateRyuPartMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gCurrentActor;

/**
 * Advances a timed Ryu part motion: decrements the motion timer, steps two offset fields by signed
 * deltas, and when the timer expires resets motion state and seeds the part from the enemy facing
 * direction.
 */
void updateRyuPartMotion(void *part) {
    u16 timer;

    timer = *(u16 *)((u8 *)part + 0x9E);
    if (timer & 0x7FFF) {
        *(u16 *)((u8 *)part + 0x9E) = timer - 1;
        *(u16 *)((u8 *)part + 0x98) += (s8)*(u8 *)((u8 *)part + 0x9C);
        *(u16 *)((u8 *)part + 0x9A) += (s8)*(u8 *)((u8 *)part + 0x9D);
        if (*(u16 *)((u8 *)part + 0x9E) == 0x8000) {
            *(s16 *)((u8 *)part + 0x38) = 0;
            *(s16 *)((u8 *)part + 0x86) = 0;
            *(s16 *)((u8 *)part + 0x3C) = 0;
            *(s16 *)((u8 *)part + 0x3A) = 0;
            *(s8 *)((u8 *)part + 0x79) = 0x1E;
            *(s16 *)((u8 *)part + 0x3E) = 0;
            *(s32 *)part |= 0x1062;
            *(u16 *)((u8 *)part + 0x40) = *(u16 *)((u8 *)gCurrentActor + 0x76);
            *(s16 *)((u8 *)part + 0x42) = 0x400;
        }
    }
}
