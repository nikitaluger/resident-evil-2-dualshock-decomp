typedef struct {
    unsigned char Routine0;
    unsigned char Status;
    signed char Sub_ctr;
    unsigned char Task_level;
    signed char Ifel_ctr[4];
    signed char Loop_ctr[4];
    signed char Loop_if_class[4][4];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char *Lbreak[4][4];
    short Lcnt[4][4];
    unsigned int Stack[4][8];
    unsigned int *pS_SP;
    unsigned char *Ret_addr[4];
} SCE_TASK;

extern unsigned char *gSceneEvtPtr[];

int func_800541A8(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Sub_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    D0 = pData[1];
    pData += 2;
    pSce->Ret_addr[Sub_ctr] = pData;
    Sub_ctr++;
    pSce->Ifel_ctr[Sub_ctr] = -1;
    pSce->Loop_ctr[Sub_ctr] = -1;
    pSce->pS_SP = pSce->Stack[Sub_ctr];
    pData = gSceneEvtPtr[0];
    pSce->Data = pData + ((unsigned short *) pData)[D0];
    pSce->Sub_ctr = Sub_ctr;
    return 1;
}
