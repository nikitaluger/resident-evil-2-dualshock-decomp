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
void initEspWorkEntries(void);

/**
 * Runs one 3-byte ESP effect command from an SCE task: kind 6 resets every ESP work slot, any other
 * kind clears the slots bound to the work matrix chosen by (kind, index). It then advances the task's
 * data pointer by 3 and returns 1 to report the command handled.
 */
int sceExecEspTask(SCE_TASK *pSce) {
    unsigned char *pCmd;
    void *pMat;
    ESP_WORK *pEsp;
    unsigned int kind;
    unsigned int slot;

    pCmd = pSce->Data;
    kind = pCmd[1];
    if (kind != 6) {
        pMat = sceGetWorkMatrix((signed char) kind, (signed char) pCmd[2]);
        for (slot = 0; slot < 0x60; slot++) {
            pEsp = &gEspSlots[slot];
            if (pEsp->pMat == pMat) {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    } else {
        initEspWorkEntries();
    }
    pSce->Data += 3;
    return 1;
}
