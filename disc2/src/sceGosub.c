/* identical to func_800541A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern unsigned char *gSceneTaskCursor[];

/**
 * Calls an SCE script subroutine by index from the current script stream.
 * Saves the return address, pushes a new sub-task level (resetting its IF/loop
 * state and stack pointer), then jumps to the indexed routine in gSceneTaskCursor.
 */
int sceGosub(SCE_TASK *pTask) {
    unsigned int routineId;
    unsigned int subCtr;
    unsigned char *pData;

    pData = pTask->Data;
    subCtr = pTask->Sub_ctr;
    routineId = pData[1];
    pData += 2;
    pTask->Ret_addr[subCtr] = pData;
    subCtr++;
    pTask->Ifel_ctr[subCtr] = -1;
    pTask->Loop_ctr[subCtr] = -1;
    pTask->pS_SP = pTask->Stack[subCtr];
    pData = gSceneTaskCursor[0];
    pTask->Data = pData + ((unsigned short *) pData)[routineId];
    pTask->Sub_ctr = subCtr;
    return 1;
}
