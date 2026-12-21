typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVars[];

void sceWorkSetParam(void *, unsigned int, int);

/**
 * SCE command handler: copies the work variable selected by the command's third byte into the work
 * parameter named by its second byte, advances the command stream by three bytes and returns 1.
 */
int sceWorkSetVar(SCE_TASK *pTask) {
    sceWorkSetParam(pTask->pWork, (unsigned int) pTask->Data[1], (int) gSceWorkVars[pTask->Data[2]]);
    pTask->Data += 3;
    return 1;
}
