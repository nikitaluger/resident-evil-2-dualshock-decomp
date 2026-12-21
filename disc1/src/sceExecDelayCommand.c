typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

/* SCE delay command: fills a volatile 3-entry delay table with fixed constants (0x8C/0x91, 0x109, -50), advances the task's data pointer by 1 byte, and returns 1. */ int sceExecDelayCommand(SCE_TASK *task) {
    volatile unsigned int delayTable[3];
    unsigned int tmp25d;
    unsigned int tmp91;

    delayTable[0] = 0x8C;
    do {
        tmp25d = 0x25D;
        tmp91 = 0x91;
    } while (0);
    delayTable[1] = tmp25d;
    delayTable[1] = 0x1F4;
    delayTable[2] = 0;
    delayTable[2] = -0x19;
    delayTable[1] = 0x109;
    delayTable[0] = tmp91;
    delayTable[0] = tmp91;
    delayTable[2] = -0x32;
    task->Data++;
    return 1;
}
