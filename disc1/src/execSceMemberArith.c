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
short *getEnemyWorkMember(void *, unsigned int);

/**
 * Executes one scene arithmetic command: reads the enemy work member number and the immediate operand
 * from the task's command stream, resolves that member's address and applies the operation to it, then
 * advances the stream by 6 bytes. Returns 1.
 */
int execSceMemberArith(SCE_TASK *pSce) {
    int operand;
    unsigned short cmdWord;
    short *pValue;

    cmdWord = ((MEMBER_CALC *) pSce->Data)->Operator_Member;
    operand = ((MEMBER_CALC *) pSce->Data)->Num;
    pValue = getEnemyWorkMember(pSce->pWork, (unsigned int) (cmdWord >> 8));
    execArithOp(cmdWord & 0xFF, pValue, (int) operand);
    pSce->Data += 6;
    return 1;
}
