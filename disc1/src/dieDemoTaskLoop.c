typedef struct {
    u8 pad[0x1B6];
    s16 m1B6;
    s16 m1B8;
} DiedemoState;
extern DiedemoState dieDemo;
extern void dieDemoDispatch(void);
extern void TaskSleep(s32);

/* The die demo task main loop: resets routine/subRoutine, then forever dispatches to the current dieDemo handler and sleeps one frame. */ void dieDemoTaskLoop(void) {
    dieDemo.m1B6 = 0;
    dieDemo.m1B8 = 0;
    while (1) {
        dieDemoDispatch();
        TaskSleep(1);
    }
}
