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

/* Evaluates an SCE script branch condition: reads the condition/loop values and jump offset from the current command, stores them for the current subroutine level, and advances the command pointer by the jump offset. */ int sceEvalBranchCondition(SCE_TASK *task) {
    unsigned int subIdx;
    unsigned char condVal;
    unsigned char loopVal;
    int jumpOfs;
    unsigned char *cmdData;

    subIdx = (signed char) task->Sub_ctr;
    cmdData = task->Data;
    condVal = cmdData[1];
    loopVal = cmdData[2];
    jumpOfs = *(short *) (cmdData + 4);
    task->Ifel_ctr[subIdx] = condVal;
    task->pS_SP = task->Stack[subIdx] + (condVal + 1);
    task->Loop_ctr[subIdx] = loopVal;
    task->Data = cmdData + jumpOfs;
    return 1;
}
