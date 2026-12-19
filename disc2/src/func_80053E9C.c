/* identical to func_80053EC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
} SCE_TASK;

unsigned int func_80053F28(SCE_TASK *, unsigned char *, unsigned char);

int func_80053E9C(SCE_TASK *pSce) {
    unsigned int Sub_ctr;
    unsigned char *pCmd;
    unsigned int Ret;
    unsigned char *pData;

    pCmd = pSce->Data;
    pData = pCmd + 2;
    pSce->Data = pData;
    Sub_ctr = (signed char) pSce->Sub_ctr;
    Ret = func_80053F28(pSce, pData, pCmd[1]);
    if (Ret != 0) {
        pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
        return 1;
    } else {
        pSce->Loop_ctr[Sub_ctr]--;
        return 1;
    }
}
