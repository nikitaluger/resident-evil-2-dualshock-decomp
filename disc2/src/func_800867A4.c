/* identical to func_800867EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern volatile s32 D_800ACCBC;
extern void (*D_800ACC9C[])(void);

void func_800867A4(void) {
    s32 i;

    D_800ACCBC++;
    for (i = 0; i < 8; i++) {
        if (D_800ACC9C[i] != 0) {
            D_800ACC9C[i]();
        }
    }
}
