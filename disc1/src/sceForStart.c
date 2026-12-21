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

unsigned int sceEvalCondition(SCE_TASK *, unsigned char *, unsigned char);

/**
 * SCE FOR-start instruction. Pushes a loop frame for the current sub-task,
 * evaluates the loop condition, and either enters the loop body or skips to
 * the stored break address when the condition is false.
 */
int sceForStart(SCE_TASK *pSce) {
    unsigned int D0;
    unsigned int Loop_ctr;
    unsigned int Sub_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    D0 = *(short *) (pData + 2);
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pData += 4;
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    if (sceEvalCondition(pSce, pData, (signed char) pData[-3]) != 0) {
        return 1;
    } else {
        pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
        pSce->Loop_ctr[Sub_ctr]--;
        return 1;
    }
}
