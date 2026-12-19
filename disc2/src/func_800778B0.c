/* identical to func_800778F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned char pad[0x3C00]; } BUF;

extern BUF D_800CBBD0[];
extern unsigned char D_800CE598;

void func_800778B0(void) {
    BUF **pKeep;

    pKeep = (BUF **) D_800CBBD0;
    *pKeep = (BUF *) ((unsigned char *) &D_800CBBD0[D_800CE598] - 0x7800);
}
