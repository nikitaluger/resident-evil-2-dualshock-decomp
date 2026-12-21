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

/**
 * SCD bytecode loop opcode handler, dispatched from the scratchpad handler table in execSceTasks. A
 * nonzero repeat count at +4 opens a loop (pushes the repeat count, body/break addresses and saved
 * if-nesting) and advances past the 6-byte header; a zero count jumps to the end offset stored at +2.
 * Always returns 1 so the task keeps running.
 */
int execSceLoop(SCE_TASK *pSce) {
    unsigned int loopOfs;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *pData;

    pData = pSce->Data;
    Sub_ctr = (signed char) pSce->Sub_ctr;
    if (*(short *) (pData + 4) != 0) {
        Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
        loopOfs = *(short *) (pData + 2);
        pSce->Lcnt[Sub_ctr][(signed char) Loop_ctr] = *(unsigned short *) (pData + 4);
        pData += 6;
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][(signed char) Loop_ctr] = pData + loopOfs;
        pSce->Lstack[Sub_ctr][(signed char) Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][(signed char) Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    } else {
        loopOfs = *(short *) (pData + 2);
        pSce->Data = pData + loopOfs + 6;
    }
    return 1;
}
