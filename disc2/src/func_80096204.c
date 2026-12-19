/* identical to func_8009624C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C4064[];
extern void func_80096230(void);
extern void func_80096298(void);

void func_80096204(void) {
    do { s32 *t = D_800C4064; t[0] = (s32)func_80096298; } while (0);
    D_800C4064[1] = (s32)func_80096230;
    D_800C4064[-1] = 0;
    D_800C4064[2] = 0;
}
