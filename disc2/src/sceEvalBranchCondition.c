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

/**
 * Handles a script branch opcode: for the current subroutine level it saves
 * the if- and loop-counters carried in the opcode, points the saved stack
 * pointer past the if-frame, and jumps the script cursor by the opcode's
 * 16-bit offset. Returns 1.
 */
int sceEvalBranchCondition(SCE_TASK *task) {
    unsigned int subIndex;
    unsigned char ifelValue;
    unsigned char loopValue;
    int jumpOffset;
    unsigned char *dataPtr;

    subIndex = (signed char) task->Sub_ctr;
    dataPtr = task->Data;
    ifelValue = dataPtr[1];
    loopValue = dataPtr[2];
    jumpOffset = *(short *) (dataPtr + 4);
    task->Ifel_ctr[subIndex] = ifelValue;
    task->pS_SP = task->Stack[subIndex] + (ifelValue + 1);
    task->Loop_ctr[subIndex] = loopValue;
    task->Data = dataPtr + jumpOffset;
    return 1;
}
