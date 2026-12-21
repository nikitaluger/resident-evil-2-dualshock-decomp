typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern short gSceWorkVars[];

void execArithOp(int, short *, int);

/* SCE command: decodes op (op byte), destination work-var index (byte 2) and source work-var index (byte 3), advances the task data pointer by 4, then runs execArithOp(op, &gSceWorkVars[dstIndex], gSceWorkVars[srcIndex]) - a 16-bit arithmetic/bitwise operation between two work variables. Always returns 1. */ int sceExecArithmeticOp(SCE_TASK *pSce) {
    int op;
    int dstIndex;
    int srcValue;
    unsigned char *cmd;

    cmd = pSce->Data;
    op = cmd[1];
    dstIndex = cmd[2];
    srcValue = gSceWorkVars[cmd[3]];
    pSce->Data = cmd + 4;
    execArithOp(op, &gSceWorkVars[dstIndex], srcValue);
    return 1;
}
