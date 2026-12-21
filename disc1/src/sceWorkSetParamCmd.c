typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad0;
    unsigned char Idx;
    short Num;
} MEMBER_SET;

void sceWorkSetParam(void *, unsigned int, int);

/* SCE command handler: applies one script parameter to an enemy work block, advances the command stream by 4, and returns 1. */ int sceWorkSetParamCmd(SCE_TASK *pSce) {
    sceWorkSetParam(pSce->pWork, (unsigned int) pSce->Data[1], (int) ((MEMBER_SET *) pSce->Data)->Num);
    pSce->Data += 4;
    return 1;
}
