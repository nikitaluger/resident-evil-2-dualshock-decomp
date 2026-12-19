typedef void (*CODE_PTR)();

extern CODE_PTR D_800A8764[24][8];

void func_80067004(void *pEm, unsigned int Kan, unsigned int Seq) {
    D_800A8764[*(unsigned char *) ((char *) pEm + 8)][*(unsigned char *) ((char *) pEm + 5)](pEm, Kan, Seq);
}
