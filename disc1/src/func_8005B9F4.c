typedef struct { unsigned char pad[2]; } BGMCTR;

extern unsigned char D_800A80AF[];
extern BGMCTR D_800D46D0[];

void func_8005B9F4(unsigned int code) {
    unsigned char *pTbl;

    pTbl = (unsigned char *) &D_800D46D0[D_800A80AF[code >> 0x18]];
    *(short *) (pTbl + ((code >> 0xF) & 0x1FE)) = (short) code;
}
