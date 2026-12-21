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
 * Handles the SCD loop opcode for the current subroutine: decrements the remaining count of the
 * innermost loop and, while it is non-zero, rewinds the script data pointer to the saved loop start.
 * When the count runs out it skips the two-byte opcode and pops the loop nesting level. Always returns
 * 1 (script still running).
 */
int execSceLoopBack(SCE_TASK *pSce) {
    unsigned int subIndex;
    unsigned int loopIndex;

    subIndex = pSce->Sub_ctr;
    loopIndex = pSce->Loop_ctr[subIndex];
    if (--pSce->Lcnt[subIndex][loopIndex]) {
        pSce->Data = pSce->Lstack[subIndex][loopIndex];
    } else {
        pSce->Data += 2;
        pSce->Loop_ctr[subIndex]--;
    }
    return 1;
}
