/* identical to func_80056644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

void *func_80056A10(signed char, signed char);
void func_8001C8C4(unsigned int, int, void *, SVECTOR *);

int func_8005661C(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned int D0;
    int D1;
    unsigned int Arg;
    SVECTOR Svec;
    void *pMat;

    pData = pSce->Data;
    D0 = *(unsigned short *) (pData + 2);
    D1 = *(unsigned short *) (pData + 4);
    pMat = func_80056A10(D1 & 0xFF, D1 >> 8);
    D1 = *(unsigned short *) (pData + 6);
    Arg = (D0 << 24) | ((D0 >> 8) << 16) | D1;
    Svec.vx = *(unsigned short *) (pData + 8);
    Svec.vy = *(unsigned short *) (pData + 10);
    Svec.vz = *(unsigned short *) (pData + 12);
    func_8001C8C4(Arg, (*(unsigned short *) (pData + 14) << 16) | pData[1], pMat, &Svec);
    pSce->Data = pData + 16;
    return 1;
}
