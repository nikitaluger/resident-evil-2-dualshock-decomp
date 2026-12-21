/* identical to func_80053F50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned short Logic_op;
    unsigned char Op;
} SCE_COND;

extern void (*gSceneRoutineTable[])();

/**
 * Evaluates a script condition expression by running the first condition opcode
 * and then combining subsequent results with AND/OR operators until the end of
 * the expression.
 */
unsigned int sceEvalCondition(SCE_TASK *pSce, unsigned char *pData, unsigned char ofs) {
    unsigned short logicOp;
    unsigned int result;
    unsigned int condResult;
    unsigned char *pEnd;

    pEnd = pData + ofs;
    result = ((unsigned int (*)(SCE_TASK *)) gSceneRoutineTable[*pData])(pSce);
    pData = pSce->Data;
    while (pData != pEnd) {
        logicOp = ((SCE_COND *) pData)->Logic_op;
        pData += 2;
        pSce->Data = pData;
        condResult = ((unsigned int (*)(SCE_TASK *)) gSceneRoutineTable[((SCE_COND *) (pData - 2))->Op])(pSce);
        pData = pSce->Data;
        if (logicOp != 0) {
            result |= condResult;
        } else {
            result &= condResult;
        }
    }
    return result;
}
