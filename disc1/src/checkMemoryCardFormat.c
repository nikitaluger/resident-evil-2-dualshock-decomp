void func_801C35D8(void);
s32 func_801C3C1C(void);
s32 func_801C3DB4(s32);

s32 checkMemoryCardFormat(s32 arg0) {
    s32 i;
    s32 result;

    i = 3;
    func_801C35D8();
    do {
        if (func_801C3DB4(arg0 * 0x10) != 0) {
            result = func_801C3C1C();
            if (result == 0) {
                return 0;
            }
        }
    } while (--i != 0);
    return result;
}
