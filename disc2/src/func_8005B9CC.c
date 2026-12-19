/* identical to func_8005B9F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { unsigned char pad[2]; } BGMCTR;

extern unsigned char D_800A806B[];
extern BGMCTR D_800D4688[];

void func_8005B9CC(unsigned int code) {
    unsigned char *pTbl;

    pTbl = (unsigned char *) &D_800D4688[D_800A806B[code >> 0x18]];
    *(short *) (pTbl + ((code >> 0xF) & 0x1FE)) = (short) code;
}
