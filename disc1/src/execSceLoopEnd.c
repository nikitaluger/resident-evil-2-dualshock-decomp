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
 * Counts down the innermost loop's remaining iterations, one per frame: when the
 * count reaches zero it skips the three-byte command and pops the loop level.
 * Always hands control back to the task scheduler (returns 2).
 */
int execSceLoopEnd(SCE_TASK *pSce) {
    unsigned int subIndex;

    subIndex = pSce->Sub_ctr;
    if (--pSce->Lcnt[subIndex][pSce->Loop_ctr[subIndex]] == 0) {
        pSce->Data += 3;
        pSce->Loop_ctr[subIndex]--;
    }
    return 2;
}
