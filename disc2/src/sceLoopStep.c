/* identical to func_80053CBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Advances one step in a scene-task loop: decrements the loop counter and either returns to the loop start or falls through past the loop body */ int sceLoopStep(SCE_TASK *pTask) {
    unsigned int subIdx;
    unsigned int loopIdx;

    subIdx = pTask->Sub_ctr;
    loopIdx = pTask->Loop_ctr[subIdx];
    if (--pTask->Lcnt[subIdx][loopIdx]) {
        pTask->Data = pTask->Lstack[subIdx][loopIdx];
    } else {
        pTask->Data += 2;
        pTask->Loop_ctr[subIdx]--;
    }
    return 1;
}
