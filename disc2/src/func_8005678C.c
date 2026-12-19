/* identical to func_800567B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void func_8001C56C(unsigned int, int, void *, SVECTOR *, SVECTOR *);

int func_8005678C(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned int D0;
    int Mat;
    unsigned int Arg;
    void *pMat;
    SVECTOR Svec;
    SVECTOR Svec2;

    pData = pSce->Data;
    D0 = *(unsigned short *) (pData + 2);
    Mat = (short) ((unsigned short *) pData)[2];
    pMat = func_80056A10((signed char) Mat, Mat >> 8);
    Arg = (D0 << 24) | ((D0 >> 8) << 16) | *(unsigned short *) (pData + 6);
    Svec.vx = *(unsigned short *) (pData + 8);
    Svec.vy = *(unsigned short *) (pData + 10);
    Svec.vz = *(unsigned short *) (pData + 12);
    Svec2.vx = *(unsigned short *) (pData + 14);
    Svec2.vy = *(unsigned short *) (pData + 16);
    Svec2.vz = *(unsigned short *) (pData + 18);
    func_8001C56C(Arg, (*(unsigned short *) (pData + 20) << 16) | pData[1], pMat, &Svec, &Svec2);
    pSce->Data = pData + 22;
    return 1;
}
