/* identical to func_80053D3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Pushes a script loop frame (start, break, and IF class) and evaluates its
 * entry condition, skipping the loop body when the condition is false.
 */
int sceForCondBegin(SCE_TASK *pSce) {
    unsigned int breakOfs;
    unsigned int depth;
    unsigned int subTask;
    unsigned char *pCode;

    pCode = pSce->Data;
    subTask = pSce->Sub_ctr;
    depth = ++pSce->Loop_ctr[subTask];
    breakOfs = *(short *) (pCode + 2);
    pSce->Lstack[subTask][depth] = pCode;
    pCode += 4;
    pSce->Data = pCode;
    pSce->Lbreak[subTask][depth] = pCode + breakOfs;
    pSce->Loop_if_class[subTask][depth] = pSce->Ifel_ctr[subTask];
    if (sceEvalCondition(pSce, pCode, (signed char) pCode[-3]) != 0) {
        return 1;
    } else {
        pSce->Data = pSce->Lbreak[subTask][depth];
        pSce->Loop_ctr[subTask]--;
        return 1;
    }
}
