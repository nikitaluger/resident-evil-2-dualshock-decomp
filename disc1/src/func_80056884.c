typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

void *sceGetWorkMatrix(signed char, signed char);
void func_8001CEFC(unsigned char, unsigned char, void *);

int func_80056884(SCE_TASK *pSce) {
    unsigned char *pData;
    void *pMat;

    pData = pSce->Data;
    pMat = sceGetWorkMatrix((signed char) pData[3], (signed char) pData[4]);
    func_8001CEFC(pSce->Data[1], pSce->Data[2], pMat);
    pSce->Data += 5;
    return 1;
}
