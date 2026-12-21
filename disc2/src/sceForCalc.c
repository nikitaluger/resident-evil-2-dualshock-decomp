typedef struct {
    u8 pad0[2];
    s8 subTask;             /* 0x02: current sub-task slot */
    u8 pad1;
    u8 ifDepth[4];          /* 0x04: IF nesting depth per sub-task */
    s8 loopDepth[4];        /* 0x08: FOR nesting depth per sub-task */
    u8 loopIfClass[4][4];    /* 0x0C: IF class captured at each loop level */
    u8 *pCode;              /* 0x1C: next bytecode to execute */
    u8 *pLoopStart[4][4];    /* 0x20: loop body start per sub-task/level */
    u8 *pLoopEnd[4][4];      /* 0x60: loop break address per sub-task/level */
    s16 loopCount[4][4];     /* 0xA0: remaining iterations per sub-task/level */
} SCE_TASK;

typedef struct {
    u16 unk0;
    s16 offset;             /* branch offset from the end of the header */
} SceForInstr;

extern s16 gSceWorkVar[];

/**
 * SCE FOR opcode handler.  The instruction selects a work variable holding the
 * loop count: when it is non-zero the loop frame is pushed (remaining count,
 * body start, break address and the enclosing IF class are saved per sub-task)
 * and execution continues into the body; otherwise the branch offset skips the
 * body.  Reached through the SCE opcode dispatch table, so it has no direct
 * callers.  Always returns 1.
 */
u32 sceForCalc(SCE_TASK *pTask) {
    register u32 loopOfs;
    register u32 subIdx;
    register u32 depth;
    register u8 *pInstr;

    pInstr = pTask->pCode;
    subIdx = pTask->subTask;
    if (gSceWorkVar[pInstr[5]]) {
        depth = ++pTask->loopDepth[subIdx];
        loopOfs = ((SceForInstr *) pInstr)->offset;
        pTask->loopCount[subIdx][depth] = gSceWorkVar[pInstr[5]];
        pTask->pCode = pInstr += 6;
        pTask->pLoopEnd[subIdx][depth] = pInstr + loopOfs;
        pTask->pLoopStart[subIdx][depth] = pInstr;
        pTask->loopIfClass[subIdx][depth] = pTask->ifDepth[subIdx];
    } else {
        loopOfs = ((SceForInstr *) pInstr)->offset;
        pTask->pCode = pInstr + loopOfs + 6;
    }
    return 1;
}
