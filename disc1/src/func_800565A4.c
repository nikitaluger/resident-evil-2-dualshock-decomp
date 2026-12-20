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

void *sceGetWorkMatrix(signed char, signed char);
void espCall(unsigned int, short, void *, SVECTOR *);

int func_800565A4(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned int D0;
    int D1;
    SVECTOR Svec;
    void *pMat;

    pData = pSce->Data;
    D0 = *(unsigned short *) (pData + 2);
    D1 = *(unsigned short *) (pData + 4);
    pMat = sceGetWorkMatrix(D1 & 0xFF, D1 >> 8);
    D1 = *(unsigned short *) (pData + 6);
    Svec.vx = *(unsigned short *) (pData + 8);
    Svec.vy = *(unsigned short *) (pData + 10);
    Svec.vz = *(unsigned short *) (pData + 12);
    espCall((D0 << 24) | ((D0 >> 8) << 16) | D1, *(short *) (pData + 14), pMat, &Svec);
    pSce->Data = pData + 16;
    return 1;
}
