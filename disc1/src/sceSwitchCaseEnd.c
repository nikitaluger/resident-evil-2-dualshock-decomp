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

/* Ends an SCE script switch/case block: restores the break address and condition class from the loop stack, decrements the loop counter for the current subroutine level. */ int sceSwitchCaseEnd(SCE_TASK *task) {
    int subIdx;
    int loopIdx;

    subIdx = (signed char) task->Sub_ctr;
    loopIdx = task->Loop_ctr[subIdx];
    task->Data = task->Lbreak[subIdx][loopIdx];
    task->Ifel_ctr[subIdx] = task->Loop_if_class[subIdx][loopIdx];
    task->Loop_ctr[subIdx] = loopIdx - 1;
    return 1;
}
