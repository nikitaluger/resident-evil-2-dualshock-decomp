extern TaskControl gTaskList[3];
extern u8 *gCurrentTask;
s32 func_800956FC(s32 a, s32 b, s32 c);
s32 switchToKernel(s32 a);
s32 EnterCriticalSection();
s32 ExitCriticalSection();

/**
 * Runs one pass of the three-slot task scheduler (TASK_MAIN, TASK_SUB, TASK_AUX).
 * For each slot it records the running task, then starts a pending task (status 2),
 * counts down a sleeping task's timer (status 1) or retires an exiting task (status 4);
 * a finished slot is marked 0x7F and its handle is handed to switchToKernel.
 */
void taskScheduler(void) {
    TaskControl *task;
    u16 sleepTime;

    task = gTaskList;
    do {
        do { gCurrentTask = (u8 *)task; } while (0);
        switch (task->status) {
        case 2:
            EnterCriticalSection();
            task->id = func_800956FC(task->param0, task->param1, task->param2);
            ExitCriticalSection();
            task->status = 0x7F;
            switchToKernel(task->id);
            break;
        case 1:
            sleepTime = --task->sleepTime;
            if ((s16)sleepTime <= 0) {
                task->status = 0x7F;
                switchToKernel(task->id);
            }
            break;
        case 4:
            task->status = 0x7F;
            switchToKernel(task->id);
            break;
        }
        task++;
    } while (task < gTaskList + 3);
}
