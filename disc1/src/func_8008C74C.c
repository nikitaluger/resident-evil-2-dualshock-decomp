extern s32 D_800D4C6C;
void func_800899C4(void);
void func_8008C82C(void);
void *func_8008CCA0(void *arg0);
void *setDsEventHook(void *arg0);
s32 DsQueueCommandForPos(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_8008C74C(s32 arg0, s32 arg1) {
    s32 var_v0;
    void *temp_s1;
    void *temp_s0;

    if (arg1 & 0x100) {
        if (arg1 & 0x20) {
            D_800D4C6C = 0;
        } else {
            D_800D4C6C = 1;
        }
        temp_s1 = func_8008CCA0((void *)func_800899C4);
        temp_s0 = setDsEventHook((void *)func_8008C82C);
        var_v0 = DsQueueCommandForPos(arg1 & 0xFF, arg0, 0x1B, 0, -1);
        if (var_v0 == 0) {
            func_8008CCA0(temp_s1);
            setDsEventHook(temp_s0);
            return 0;
        }
        return var_v0;
    }
    return DsQueueCommandForPos(arg1 & 0xFF, arg0, 0x1B, 0, -1);
}
