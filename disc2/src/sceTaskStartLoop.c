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
 * Starts a nested SCE bytecode loop or block frame: reads the 4-byte instruction
 * header (signed body length) at the current code pointer, advances the pointer
 * and records the body start, break address and the current IF class for the new
 * loop level of the current sub-task.
 */
int sceTaskStartLoop(SCE_TASK *pTask) {
    unsigned int bodyLen;
    unsigned int subIdx;
    unsigned int loopIdx;
    unsigned char *pCode;

    pCode = pTask->Data;
    subIdx = pTask->Sub_ctr;
    loopIdx = ++pTask->Loop_ctr[subIdx];
    bodyLen = *(short *) (pCode + 2);
    pCode += 4;
    pTask->Data = pCode;
    pTask->Lstack[subIdx][loopIdx] = pCode;
    pTask->Lbreak[subIdx][loopIdx] = pCode + bodyLen;
    pTask->Loop_if_class[subIdx][loopIdx] = pTask->Ifel_ctr[subIdx];
    return 1;
}
