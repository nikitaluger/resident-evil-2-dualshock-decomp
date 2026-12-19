/* identical to func_800565A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void func_8001BF10(unsigned int, short, void *, SVECTOR *);

int func_8005657C(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned int D0;
    int D1;
    SVECTOR Svec;
    void *pMat;

    pData = pSce->Data;
    D0 = *(unsigned short *) (pData + 2);
    D1 = *(unsigned short *) (pData + 4);
    pMat = func_80056A10(D1 & 0xFF, D1 >> 8);
    D1 = *(unsigned short *) (pData + 6);
    Svec.vx = *(unsigned short *) (pData + 8);
    Svec.vy = *(unsigned short *) (pData + 10);
    Svec.vz = *(unsigned short *) (pData + 12);
    func_8001BF10((D0 << 24) | ((D0 >> 8) << 16) | D1, *(short *) (pData + 14), pMat, &Svec);
    pSce->Data = pData + 16;
    return 1;
}
