typedef struct {
    u8 pad[0x1B6];
    s16 m1B6;
    s16 m1B8;
} DiedemoState;
extern DiedemoState dieDemo;
extern void func_801900DC(void);
extern void TaskSleep(s32);

void func_8019009C(void) {
    dieDemo.m1B6 = 0;
    dieDemo.m1B8 = 0;
    while (1) {
        func_801900DC();
        TaskSleep(1);
    }
}
