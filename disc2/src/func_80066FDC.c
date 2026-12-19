/* identical to func_80067004 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef void (*CODE_PTR)();

extern CODE_PTR D_800A8720[24][8];

void func_80066FDC(void *pEm, unsigned int Kan, unsigned int Seq) {
    D_800A8720[*(unsigned char *) ((char *) pEm + 8)][*(unsigned char *) ((char *) pEm + 5)](pEm, Kan, Seq);
}
