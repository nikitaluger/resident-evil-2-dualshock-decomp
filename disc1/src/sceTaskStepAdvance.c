typedef struct {
    unsigned char pad0[2];
    signed char Sub_ctr;
    unsigned char pad3[5];
    signed char Loop_ctr[4];
    unsigned char padC[0x10];
    unsigned char *Data;
    unsigned char *Lstack[4][4];
    unsigned char pad60[0x40];
    short Lcnt[4][4];
} SCE_TASK;

/* SCE task step: advances the task's data pointer, increments the sub-index loop counter and records the next 16-bit value into the task's loop counter table. */ int sceTaskStepAdvance(SCE_TASK *task) {
    int subIndex;
    unsigned char nextLoop;
    unsigned char *data;

    data = task->Data;
    subIndex = (signed char) task->Sub_ctr;
    task->Data = data + 1;
    nextLoop = task->Loop_ctr[subIndex] + 1;
    task->Loop_ctr[subIndex] = nextLoop;
    task->Lcnt[subIndex][(signed char) nextLoop] = *(short *) (data + 2);
    return 1;
}
