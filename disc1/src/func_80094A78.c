s32 func_80094E88(void);
s32 func_80094D58(void);

s32 func_80094A78(s32 arg0) {
    if (arg0 != 0) {
        return ((u32)func_80094E88() >> 0x1D) & 1;
    }
    return func_80094D58();
}
