/* identical to func_801BFD14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80032000(void);
s32 func_80032154(s32);
void func_800320FC(s32);
void func_80032128(s32);
void func_801BFF10(void);
extern s8 D_800DFBD3;

void func_801BFD14(void) {
    s32 arg;
    if (func_80032154(0) == 1) {
        func_800320FC(0);
        func_801BFF10();
        arg = 0;
    } else if (func_80032154(2) == 1) {
        func_800320FC(2);
        func_801BFF10();
        D_800DFBD3 = 0;
        arg = 2;
    } else {
        return;
    }
    func_80032128(arg);
    func_80032000();
}
