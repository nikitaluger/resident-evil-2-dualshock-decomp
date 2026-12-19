typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern unsigned int *D_800A78C8[];

int func_800543B4(SCE_TASK *pSce) {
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
    pFlg = D_800A78C8[D0] + (D1 >> 5);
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
