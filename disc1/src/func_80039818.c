extern u8 D_800CFB7C;

void func_800320E0(s32 arg0);
void func_8002C324(s32 arg0);
void func_8003A9F4(void);
void rodemTerminalUpdate(void);
void TaskSleep(s32 arg0);
void func_8003210C(s32 arg0);
void func_80031FE4(void);

void func_80039818(void) {
    s32 one;

    func_800320E0(0);
    func_8002C324(0);
    one = 1;
loop_1:
    {
        s32 v = D_800CFB7C & 3;
        if (v == 0) goto L80039860;
        if (v == one) goto L80039870;
        goto L80039888;
    L80039860:
        func_8003A9F4();
        goto L80039878;
    L80039870:
        rodemTerminalUpdate();
    L80039878:
        TaskSleep(1);
        goto loop_1;
    L80039888:
        func_8003210C(0);
        func_80031FE4();
        return;
    }
}
