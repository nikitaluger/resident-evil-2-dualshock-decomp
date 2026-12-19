s32 Rnd();                                /* extern */
s32 updateEspCurrentAnimRand();                                /* extern */
extern void *gEspCurrent;

void func_800223F8(void) {
    s32 r;

    updateEspCurrentAnimRand();
    *(s8 *) ((s8 *) gEspCurrent + 0x1B) = 2;
    r = Rnd();
    *(s16 *) ((s8 *) gEspCurrent + 0x42) = (s16) ((r % 4) + 0xA);
}
