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
 * SCD loop-entry opcode: pushes a loop frame for the current sub-task, saving the loop body start for
 * continue, the break address from the command's 16-bit offset, and the current if-nesting level.
 * Always returns 1 so the script task keeps running.
 */
int scePushLoopFrame(SCE_TASK *pSce) {
    unsigned int breakOffset;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *pStream;

    pStream = pSce->Data;
    Sub_ctr = pSce->Sub_ctr;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    breakOffset = *(short *) (pStream + 2);
    pStream += 4;
    pSce->Data = pStream;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pStream;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pStream + breakOffset;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    return 1;
}
