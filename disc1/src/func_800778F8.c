typedef struct { unsigned char pad[0x3C00]; } BUF;

extern BUF D_800CBC18[];
extern unsigned char gCbufId;

void func_800778F8(void) {
    BUF **pKeep;

    pKeep = (BUF **) D_800CBC18;
    *pKeep = (BUF *) ((unsigned char *) &D_800CBC18[gCbufId] - 0x7800);
}
