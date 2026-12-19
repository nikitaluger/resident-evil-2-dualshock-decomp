s32 func_80081714(s16);

s32 func_80081530(s16 arg0) {
    if ((u16)arg0 < 0x18) {
        func_80081714(arg0);
        return 0;
    }
    return -1;
}
