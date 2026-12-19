/* identical to func_80053B1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

int func_80053AF4(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = (signed char) pSce->Sub_ctr;
    if (*(short *) (pData + 4) != 0) {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        D0 = *(short *) (pData + 2);
        pSce->Lcnt[Sub_ctr][(signed char) Loop_ctr] = *(unsigned short *) (pData + 4);
        pData += 6;
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][(signed char) Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][(signed char) Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][(signed char) Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    } else {
        D0 = *(short *) (pData + 2);
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}
