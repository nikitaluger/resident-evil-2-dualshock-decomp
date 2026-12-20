typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[0x52];
    void *pMat;
    unsigned char pad70[0xC];
} ESP_WORK;

typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern ESP_WORK gEspSlots[];

void *sceGetWorkMatrix(signed char, signed char);
void func_8001D07C(void);

int func_80056930(SCE_TASK *pSce) {
    unsigned char *pData;
    void *pMat;
    ESP_WORK *pEsp;
    unsigned int Kind;
    unsigned int i;

    pData = pSce->Data;
    Kind = pData[1];
    if (Kind != 6) {
        pMat = sceGetWorkMatrix((signed char) Kind, (signed char) pData[2]);
        for (i = 0; i < 0x60; i++) {
            pEsp = &gEspSlots[i];
            if (pEsp->pMat == pMat) {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    } else {
        func_8001D07C();
    }
    pSce->Data += 3;
    return 1;
}
