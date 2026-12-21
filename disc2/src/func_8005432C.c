/* identical to func_80054354 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char pad[2];
    unsigned short Bit_OnOff;
} CK;

extern unsigned int *gSceFlagWork[];

int func_8005432C(SCE_TASK *pSce) {
    unsigned char *pData;
    int D0;
    int D1;
    int D2;
    unsigned int *pFlg;

    pData = pSce->Data;
    D0 = pData[1];
    D1 = ((CK *) pData)->Bit_OnOff;
    pSce->Data = pData + 4;
    pFlg = gSceFlagWork[D0] + ((D1 >> 5) & 7);
    if (*pFlg & (0x80000000U >> (D1 & 0x1F))) {
        D2 = 1;
    } else {
        D2 = 0;
    }
    if ((D1 >> 8) == 0) {
        D2 ^= 1;
    }
    return D2;
}
