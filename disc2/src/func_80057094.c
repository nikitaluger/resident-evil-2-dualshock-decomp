/* identical to func_800570BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[0x1D4];
    unsigned short free0;
    unsigned short free1;
} WORK_ROT;

int func_80057094(SCE_TASK *pSce) {
    unsigned char *pData;

    pData = pSce->Data;
    switch (pData[1]) {
    case 0:
        ((WORK_ROT *) pSce->pWork)->free0 = *(unsigned short *) (pData + 2);
        break;
    case 1:
        ((WORK_ROT *) pSce->pWork)->free1 = *(unsigned short *) (pData + 2);
        break;
    }
    pSce->Data += 4;
    return 1;
}
