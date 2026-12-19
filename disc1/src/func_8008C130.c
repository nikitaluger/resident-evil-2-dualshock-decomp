void dsCQEnqueue(s32, s32, s32, s32);

void func_8008C130(s32 arg0, s32 arg1) {
    dsCQEnqueue(arg0 & 0xFF, arg1, 0, 0);
}
