/* SCE script-task state (prefix of the 0x174-byte task slot): per sub-task IF
 * and loop nesting depths, the bytecode cursor and the loop iteration stack. */
typedef struct {
    u8 pad0[2];
    s8 subTask;              /* 0x02: current sub-task slot */
    u8 pad3[5];
    s8 loopDepth[4];         /* 0x08: loop nesting depth per sub-task */
    u8 padC[0x10];
    u8 *pCode;               /* 0x1C: next bytecode to execute */
    u8 *pLoopStart[4][4];    /* 0x20: loop body start per sub-task/level */
    u8 pad60[0x40];
    s16 loopCount[4][4];     /* 0xA0: remaining iterations per sub-task/level */
} SceTask;

/**
 * SCE loop-begin opcode handler: raises the loop nesting depth of the current
 * sub-task, saves the iteration count read from the script stream for the new
 * level and advances the code pointer by one byte.  Returns 1 so the next
 * opcode runs in the same pass.  Reached through the SCE opcode dispatch table.
 */
int sceLoopBeginCount(SceTask *pTask) {
    int subIdx;
    u8 depth;
    u8 *pCode;

    pCode = pTask->pCode;
    subIdx = (s8) pTask->subTask;
    pTask->pCode = pCode + 1;
    depth = pTask->loopDepth[subIdx] + 1;
    pTask->loopDepth[subIdx] = depth;
    pTask->loopCount[subIdx][(s8) depth] = *(s16 *) (pCode + 2);
    return 1;
}
