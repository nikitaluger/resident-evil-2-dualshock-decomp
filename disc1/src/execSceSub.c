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

extern unsigned char *gSceneEventPtr[];

/**
 * SCD subroutine-call opcode: the two-byte command names an entry in the scene
 * event offset table. Saves the return address, opens a subroutine level with
 * empty if/loop counters, then jumps to the entry. Returns 1 so the task
 * scheduler immediately dispatches the first command of the subroutine.
 */
int execSceSub(SCE_TASK *pSce) {
    unsigned int subId;
    unsigned int subIndex;
    unsigned char *pCmd;

    pCmd = pSce->Data;
    subIndex = pSce->Sub_ctr;
    subId = pCmd[1];
    pCmd += 2;
    pSce->Ret_addr[subIndex] = pCmd;
    subIndex++;
    pSce->Ifel_ctr[subIndex] = -1;
    pSce->Loop_ctr[subIndex] = -1;
    pSce->pS_SP = pSce->Stack[subIndex];
    pCmd = gSceneEventPtr[0];
    pSce->Data = pCmd + ((unsigned short *) pCmd)[subId];
    pSce->Sub_ctr = subIndex;
    return 1;
}
