/* identical to func_80056188 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned char pad[2];
    unsigned short Operator_Member;
    short Num;
} MEMBER_CALC;

void execArithOp(int, short *, int);
short *getObjFieldPtr(void *, unsigned int);

/**
 * Applies an arithmetic operation with an immediate operand to a selected object-work field, then
 * advances the script pointer.
 */
int sceApplyImmediateToObjField(SCE_TASK *task) {
    int immediate;
    unsigned short opField;
    short *fieldPtr;

    opField = ((MEMBER_CALC *) task->Data)->Operator_Member;
    immediate = ((MEMBER_CALC *) task->Data)->Num;
    fieldPtr = getObjFieldPtr(task->pWork, (unsigned int) (opField >> 8));
    execArithOp(opField & 0xFF, fieldPtr, (int) immediate);
    task->Data += 6;
    return 1;
}
