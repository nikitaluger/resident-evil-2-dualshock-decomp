extern unsigned char titleSpecialStartTask[];
extern void func_801900DC(void);
extern void taskSleep(int);

void func_8019009C(void) {
    *(short *)(titleSpecialStartTask + 0x19E) = 0;
    *(short *)(titleSpecialStartTask + 0x1A0) = 0;
    while (1) {
        func_801900DC();
        taskSleep(1);
    }
}
