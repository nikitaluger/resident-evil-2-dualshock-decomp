typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

int mergeSlideOtValue(void);

/**
 * SCE script opcode handler: terminates the current screen line in the ordering table via
 * mergeSlideOtValue, skips the one-byte opcode in the task's script pointer and returns 1 so the task
 * keeps running.
 */
int sceExecEndLine(SCE_TASK *pTask) {
    ((int (*)(void)) mergeSlideOtValue)();
    pTask->Data++;
    return 1;
}
