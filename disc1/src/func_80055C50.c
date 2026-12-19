typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short D_800D47EC[];

void sceWorkSetParam(void *, unsigned int, int);

int func_80055C50(SCE_TASK *pSce) {
    sceWorkSetParam(pSce->pWork, (unsigned int) pSce->Data[1], (int) D_800D47EC[pSce->Data[2]]);
    pSce->Data += 3;
    return 1;
}
