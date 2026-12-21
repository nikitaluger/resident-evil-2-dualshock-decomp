typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;       /* 0x1C current position in the opcode stream */
} SCE_TASK;

/* One conditional opcode: a logic selector followed by a table index. */
typedef struct {
    unsigned short Logic_op;  /* 0 = AND the next result, non-zero = OR it */
    unsigned char Op;         /* index into gSceneOpcodeTable */
} SCE_COND;

extern void (*gSceneOpcodeTable[])();

/**
 * Evaluates a run of scene opcodes for a task. The first opcode at pData is
 * executed directly, then each following (logic, opcode) pair is dispatched
 * through gSceneOpcodeTable and folded into the result with AND or OR depending
 * on its logic selector, until pEnd is reached. Returns the combined result.
 */
unsigned int sceEvalCondition(SCE_TASK *pSce, unsigned char *pData, unsigned char length) {
    unsigned short logicOp;
    unsigned int result;
    unsigned int cmdResult;
    unsigned char *pEnd;

    pEnd = pData + length;
    result = ((unsigned int (*)(SCE_TASK *)) gSceneOpcodeTable[*pData])(pSce);
    pData = pSce->Data;
    while (pData != pEnd) {
        logicOp = ((SCE_COND *) pData)->Logic_op;
        pData += 2;
        pSce->Data = pData;
        cmdResult = ((unsigned int (*)(SCE_TASK *)) gSceneOpcodeTable[((SCE_COND *) (pData - 2))->Op])(pSce);
        pData = pSce->Data;
        if (logicOp != 0) {
            result |= cmdResult;
        } else {
            result &= cmdResult;
        }
    }
    return result;
}
