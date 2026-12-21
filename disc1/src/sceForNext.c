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
 * SCD FOR-next opcode, the back edge of a FOR loop: evaluates the loop
 * condition for the current sub-task. While it holds, execution jumps back to
 * the loop body start saved in Lstack; when it fails, the loop counter is
 * popped and execution continues past the loop. Always returns 1 so the task
 * keeps running.
 */
int sceForNext(SCE_TASK *pSce) {
    unsigned int subIndex;
    unsigned char *pCmd;
    unsigned int condResult;
    unsigned char *pData;

    pCmd = pSce->Data;
    pData = pCmd + 2;
    pSce->Data = pData;
    subIndex = (signed char) pSce->Sub_ctr;
    condResult = sceEvalCondition(pSce, pData, pCmd[1]);
    if (condResult != 0) {
        pSce->Data = pSce->Lstack[subIndex][pSce->Loop_ctr[subIndex]];
        return 1;
    } else {
        pSce->Loop_ctr[subIndex]--;
        return 1;
    }
}
