/* identical to func_800545D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

extern short gSceWorkVar[];

void execArithOp(int, short *, int);

/**
 * SCE command that applies an arithmetic operation to a destination work variable using another work
 * variable as the source value.
 */
int sceWorkCalc(SCE_TASK *pTask) {
    int op;
    int dstIndex;
    int srcValue;
    unsigned char *pData;

    pData = pTask->Data;
    op = pData[1];
    dstIndex = pData[2];
    srcValue = gSceWorkVar[pData[3]];
    pTask->Data = pData + 4;
    execArithOp(op, &gSceWorkVar[dstIndex], srcValue);
    return 1;
}
