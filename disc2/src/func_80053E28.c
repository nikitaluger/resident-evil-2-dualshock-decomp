/* identical to func_80053E50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_80053E28(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = *(short *) (pData + 2);
    pData += 4;
    pSce->Data = pData;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    return 1;
}
