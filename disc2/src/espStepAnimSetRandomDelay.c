/* identical to espStepAnimSetRandomDelay in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 randByte();                                /* extern */
s32 stepEspAnim();                                /* extern */
extern void *gEspWork;

/**
 * Advances the current ESP animation, then sets work fields 0x1B to 2 and 0x42 to a random delay in
 * the 10..13 range.
 */
void espStepAnimSetRandomDelay(void) {
    s32 delay;

    stepEspAnim();
    *(s8 *) ((s8 *) gEspWork + 0x1B) = 2;
    delay = randByte();
    *(s16 *) ((s8 *) gEspWork + 0x42) = (s16) ((delay % 4) + 0xA);
}
