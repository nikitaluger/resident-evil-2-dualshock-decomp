/* identical to func_80053A24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad0[2];
    signed char Sub_ctr;
    unsigned char pad3[5];
    signed char Loop_ctr[4];
    unsigned char padC[0x10];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char pad60[0x40];
    short Lcnt[4][4];
} SCE_TASK;

/**
 * Decrements the active SCE loop iteration count for the current sub-task.
 * When the count reaches zero, advances the script pointer past the 3-byte loop
 * opcode and pops the loop level; returns 2.
 */
int sceLoopEndDec(SCE_TASK *pTask) {
    unsigned int subCtr;

    subCtr = pTask->Sub_ctr;
    if (--pTask->Lcnt[subCtr][pTask->Loop_ctr[subCtr]] == 0) {
        pTask->Data += 3;
        pTask->Loop_ctr[subCtr]--;
    }
    return 2;
}
