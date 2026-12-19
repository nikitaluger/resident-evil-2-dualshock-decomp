/* identical to func_800543B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned int *D_800A7884[];

int func_8005438C(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned char D0;
    int D1;
    int D2;
    unsigned int *pFlg;
    unsigned int Top;
    int Bit;

    pData = pSce->Data;
    D0 = pData[1];
    D1 = pData[2];
    D2 = pData[3];
    pSce->Data = pData + 4;
    pFlg = D_800A7884[D0] + (D1 >> 5);
    Bit = D1 & 0x1F;
    Top = 0x80000000U;
    switch (D2) {
    case 0:
        *pFlg &= ~(Top >> Bit);
        return 1;
    case 1:
        *pFlg |= Top >> Bit;
        return 1;
    case 7:
        *pFlg ^= Top >> Bit;
        return 1;
    }
    return 1;
}
