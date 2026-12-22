extern unsigned char titleSpecialStartTask[];
extern void diedemoDispatchState(void);
extern void taskSleep(int);

/**
 * Death-demo task entry: clears the state index fields in the title-special work area, then loops
 * forever dispatching the current death-demo state handler and sleeping one frame. It never returns;
 * the scheduler enters it as a task.
 */
void diedemoTask(void) {
    *(short *)(titleSpecialStartTask + 0x19E) = 0;
    *(short *)(titleSpecialStartTask + 0x1A0) = 0;
    while (1) {
        diedemoDispatchState();
        taskSleep(1);
    }
}
