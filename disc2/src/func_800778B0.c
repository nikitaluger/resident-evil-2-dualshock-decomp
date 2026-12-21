/* identical to func_800778F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned char pad[0x3C00]; } BUF;

extern BUF gPrimBufferPtr[];
extern unsigned char gDrawBufferId;

void func_800778B0(void) {
    BUF **pKeep;

    pKeep = (BUF **) gPrimBufferPtr;
    *pKeep = (BUF *) ((unsigned char *) &gPrimBufferPtr[gDrawBufferId] - 0x7800);
}
