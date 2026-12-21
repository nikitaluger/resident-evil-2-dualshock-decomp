/* identical to func_800223F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 randByte();                                /* extern */
s32 stepEspAnim();                                /* extern */
extern void *gEspWork;

void func_800223F8(void) {
    s32 r;

    stepEspAnim();
    *(s8 *) ((s8 *) gEspWork + 0x1B) = 2;
    r = randByte();
    *(s16 *) ((s8 *) gEspWork + 0x42) = (s16) ((r % 4) + 0xA);
}
