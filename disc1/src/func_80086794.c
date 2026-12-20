extern s32 D_800ACCE0[];
extern s32 vsyncCount;
extern s32 *D_800ACD04;
extern void func_80086890(s32 *arg0, s32 arg1);
extern void func_800860B4(s32 arg0, void *arg1);
extern s32 func_80086864(s32 arg0, s32 arg1);
extern void func_800867EC(void);

void *func_80086794(void) {
    *D_800ACD04 = 0x107;
    vsyncCount = 0;
    func_80086890(D_800ACCE0, 8);
    func_800860B4(0, func_800867EC);
    return func_80086864;
}
