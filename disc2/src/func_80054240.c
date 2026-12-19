/* identical to func_80054268 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
} SCE_TASK;

int func_80054240(SCE_TASK *pSce) {
    int Sub_idx;
    int Loop_idx;

    Sub_idx = (signed char) pSce->Sub_ctr;
    Loop_idx = pSce->Loop_ctr[Sub_idx];
    pSce->Data = pSce->Lbreak[Sub_idx][Loop_idx];
    pSce->Ifel_ctr[Sub_idx] = pSce->Loop_if_class[Sub_idx][Loop_idx];
    pSce->Loop_ctr[Sub_idx] = Loop_idx - 1;
    return 1;
}
