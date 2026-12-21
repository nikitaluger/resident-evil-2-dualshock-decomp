typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVars[];

short *getEnemyWorkMember(void *, unsigned int);
void execArithOp(int, short *, int);

/**
 * SCD script command handler: reads a 4-byte command, resolves the enemy work member named by byte 2,
 * applies the arithmetic op in byte 1 with the operand gSceWorkVars[byte 3], then advances the command
 * stream by four bytes and returns 1 (command handled).
 */
int execSceWorkArith(SCE_TASK *pSce) {
    short *pValue;

    pValue = getEnemyWorkMember(pSce->pWork, (unsigned int) pSce->Data[2]);
    execArithOp((unsigned int) pSce->Data[1], pValue, (int) gSceWorkVars[pSce->Data[3]]);
    pSce->Data += 4;
    return 1;
}
