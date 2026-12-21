/* identical to func_80053EC4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Status;
    signed char Sub_ctr;
    unsigned char Task_level;
    signed char Ifel_ctr[4];
    signed char Loop_ctr[4];
    signed char Loop_if_class[4][4];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char *Lbreak[4][4];
    short Lcnt[4][4];
    unsigned int Stack[4][8];
    unsigned int *pS_SP;
} SCE_TASK;

unsigned int sceEvalCondition(SCE_TASK *, unsigned char *, unsigned char);

/**
 * Evaluates a SCE script IF condition: advances the command pointer past the opcode, calls
 * sceEvalCondition, and on success jumps to the loop stack else decrements the loop counter; always
 * returns 1.
 */
int sceEvalIfCondition(SCE_TASK *task) {
    unsigned int Sub_ctr;
    unsigned char *cmd;
    unsigned int Ret;
    unsigned char *data;

    cmd = task->Data;
    data = cmd + 2;
    task->Data = data;
    Sub_ctr = (signed char) task->Sub_ctr;
    Ret = sceEvalCondition(task, data, cmd[1]);
    if (Ret != 0) {
        task->Data = task->Lstack[Sub_ctr][task->Loop_ctr[Sub_ctr]];
        return 1;
    } else {
        task->Loop_ctr[Sub_ctr]--;
        return 1;
    }
}
