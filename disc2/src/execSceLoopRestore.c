typedef struct {
    unsigned char pad0[2];
    signed char subTask;             /* 0x02: current sub-task slot */
    unsigned char pad3[5];
    signed char loopDepth[4];        /* 0x08: loop nesting depth per sub-task */
    unsigned char padC[0x10];
    unsigned char *pCode;            /* 0x1C: next bytecode to execute */
    unsigned char *pLoopStart[4][4]; /* 0x20: saved loop body start per sub-task/level */
} SCE_TASK;

/**
 * SCE loop-restore handler: rewinds the code pointer to the saved start of the
 * current loop body and pops the loop nesting level.  Returns 1 so the VM keeps
 * running.  Reached through the SCE opcode dispatch table.
 */
int execSceLoopRestore(SCE_TASK *pTask) {
    signed char subIdx;

    subIdx = pTask->subTask;
    pTask->pCode = pTask->pLoopStart[subIdx][pTask->loopDepth[subIdx]];
    pTask->loopDepth[subIdx] = pTask->loopDepth[subIdx] - 1;
    return 1;
}
