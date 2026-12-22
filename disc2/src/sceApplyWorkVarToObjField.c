/* identical to func_800561F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

extern short gSceWorkVar[];

short *getObjFieldPtr(void *, unsigned int);
void execArithOp(int, short *, int);

/**
 * Script opcode that applies an arithmetic operation between an object field and a script work
 * variable, then advances the script pointer.
 */
int sceApplyWorkVarToObjField(SCE_TASK *task) {
    short *fieldPtr;

    fieldPtr = getObjFieldPtr(task->pWork, (unsigned int) task->Data[2]);
    execArithOp((unsigned int) task->Data[1], fieldPtr, (int) gSceWorkVar[task->Data[3]]);
    task->Data += 4;
    return 1;
}
