/* identical to func_80056930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK gEspWorkArray[];

void *getWorkMatrix(signed char, signed char);
void clearAllEspWorks(void);

/**
 * SCE script command that clears ESP effects bound to a target work matrix, or clears all ESP effects
 * when kind is 6, then advances the script.
 */
int sceExecEspTask(SCE_TASK *pSce) {
    unsigned char *pData;
    void *pMat;
    ESP_WORK *pEsp;
    unsigned int kind;
    unsigned int i;

    pData = pSce->Data;
    kind = pData[1];
    if (kind != 6) {
        pMat = getWorkMatrix((signed char) kind, (signed char) pData[2]);
        for (i = 0; i < 0x60; i++) {
            pEsp = &gEspWorkArray[i];
            if (pEsp->pMat == pMat) {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    } else {
        clearAllEspWorks();
    }
    pSce->Data += 3;
    return 1;
}
