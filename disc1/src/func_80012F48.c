extern s32 gStatusFlags[];
extern s8 D_800D5301;
void setDsCommandHook(s32 arg0);
s32 dsCQEnqueue(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007CE70(s32 arg0, s32 arg1, s32 arg2);
void func_80013B4C(s32 arg0);

void func_80012F48(void) {
    setDsCommandHook(0);
    while (dsCQEnqueue(9, 0, 0, -1) == 0) {
    }
    D_800D5301 = 0;
    (*(s32 *)((0 << 2) + (u8 *)gStatusFlags)) &= ~0x20;
    func_8007CE70(0, 0, 0);
    func_80013B4C(0);
}
