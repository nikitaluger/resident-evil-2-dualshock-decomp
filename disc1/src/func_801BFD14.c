void func_80031FE4(void);
s32 func_80032138(s32);
void func_800320E0(s32);
void func_8003210C(s32);
void func_801BFF10(void);
extern s8 D_800DFC1B;

void func_801BFD14(void) {
    s32 arg;
    if (func_80032138(0) == 1) {
        func_800320E0(0);
        func_801BFF10();
        arg = 0;
    } else if (func_80032138(2) == 1) {
        func_800320E0(2);
        func_801BFF10();
        D_800DFC1B = 0;
        arg = 2;
    } else {
        return;
    }
    func_8003210C(arg);
    func_80031FE4();
}
