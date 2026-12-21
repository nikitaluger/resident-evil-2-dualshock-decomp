/* identical to func_80055154 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Id;
    unsigned char Type;
    unsigned char pad2[0xA];
    short Data[4];
    short W;
} SCE_AOT;

extern SCE_AOT *gSceAotTable[];

int func_8005512C(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int D1;
    unsigned int D2;
    short *A0;
    SCE_AOT *pAot;
    unsigned char *pData;

    pData = pSce->Data;
    pAot = gSceAotTable[(signed char) pData[1]];
    D0 = pAot->Type;
    pAot->Id = pData[2];
    pAot->Type = pData[3] | (D0 & 0x80);
    if (D0 & 0x80) {
        A0 = &pAot->W;
    } else {
        A0 = pAot->Data;
    }
    D0 = *(short *) (pData + 4);
    D1 = *(short *) (pData + 6);
    D2 = *(short *) (pData + 8);
    A0[1] = D1;
    A0[0] = D0;
    A0[2] = D2;
    pSce->Data = pData + 10;
    return 1;
}
