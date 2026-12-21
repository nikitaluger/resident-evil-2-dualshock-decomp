typedef struct {
    unsigned char pad0[2];
    signed char Sub_ctr;
    unsigned char pad3[5];
    signed char Loop_ctr[4];
    unsigned char padC[0x10];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
} SCE_TASK;

/**
 * Ends the current SCE script loop step: rewinds the script data pointer to the address saved on the
 * loop stack for the current subroutine and pops one loop nesting level. Always returns 1 (the script
 * keeps running).
 */
int execSceLoopRestore(SCE_TASK *task) {
    signed char subIndex;

    subIndex = task->Sub_ctr;
    task->Data = task->Lstack[subIndex][task->Loop_ctr[subIndex]];
    task->Loop_ctr[subIndex] = task->Loop_ctr[subIndex] - 1;
    return 1;
}
