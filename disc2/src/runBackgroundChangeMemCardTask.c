/* identical to runBackgroundChangeMemCardTask in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void taskExit(void);
s32 getTaskStatus(s32);
void taskSuspend(s32);
void taskSignal(s32);
void runMemoryCardScreen(void);
extern s8 gBgChangeFlag;

/* Background-change task: if task 0 is sleeping, suspends it and runs the memory card screen; else if task 2 is sleeping, suspends it, runs the memory card screen, clears the background-change flag and signals task 2; then exits the current task. */ void runBackgroundChangeMemCardTask(void) {
    s32 taskIdx;
    if (getTaskStatus(0) == 1) {
        taskSuspend(0);
        runMemoryCardScreen();
        taskIdx = 0;
    } else if (getTaskStatus(2) == 1) {
        taskSuspend(2);
        runMemoryCardScreen();
        gBgChangeFlag = 0;
        taskIdx = 2;
    } else {
        return;
    }
    taskSignal(taskIdx);
    taskExit();
}
