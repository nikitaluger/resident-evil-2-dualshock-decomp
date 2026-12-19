extern s32 D_800ACCE0[];

void func_80086864(s32 arg0, s32 arg1) {
    if (arg1 != D_800ACCE0[arg0]) {
        D_800ACCE0[arg0] = arg1;
    }
}
