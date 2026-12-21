/* identical to func_80056884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

void *getWorkMatrix(signed char, signed char);
void espKillWorkById(unsigned char, unsigned char, void *);

int func_8005685C(SCE_TASK *pSce) {
    unsigned char *pData;
    void *pMat;

    pData = pSce->Data;
    pMat = getWorkMatrix((signed char) pData[3], (signed char) pData[4]);
    espKillWorkById(pSce->Data[1], pSce->Data[2], pMat);
    pSce->Data += 5;
    return 1;
}
