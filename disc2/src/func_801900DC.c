/* identical to func_801900DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern char gDiedemoCamera[];

void func_801900DC(void) {
    ((void (**)(void))(gDiedemoCamera + 0x18))[*(u16 *)0x80193872]();
}
