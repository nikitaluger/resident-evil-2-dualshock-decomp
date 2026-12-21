/* identical to func_80053B1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    unsigned char *Ret_addr[4];
} SCE_TASK;

/* SCE task command: begins a loop — if the loop count at data+4 is non-zero, increments the loop counter and pushes the break address, stack address and if-counter onto the task's loop stack, advancing the data cursor by 6; otherwise skips forward by offset+6 to exit the loop. Returns 1. */ int sceLoopBegin(SCE_TASK *task) {
    unsigned int offset;
    unsigned int Sub_ctr;
    unsigned int Loop_ctr;
    unsigned char *data;

    data = task->Data;
    Sub_ctr = (signed char) task->Sub_ctr;
    if (*(short *) (data + 4) != 0) {
        Loop_ctr = ++task->Loop_ctr[Sub_ctr];
        offset = *(short *) (data + 2);
        task->Lcnt[Sub_ctr][(signed char) Loop_ctr] = *(unsigned short *) (data + 4);
        data += 6;
        task->Data = data;
        task->Lbreak[Sub_ctr][(signed char) Loop_ctr] = data + offset;
        task->Lstack[Sub_ctr][(signed char) Loop_ctr] = data;
        task->Loop_if_class[Sub_ctr][(signed char) Loop_ctr] = task->Ifel_ctr[Sub_ctr];
    } else {
        offset = *(short *) (data + 2);
        task->Data = data + offset + 6;
    }
    return 1;
}
