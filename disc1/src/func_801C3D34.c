void func_801C3630(void);
s32 func_801C3DC4(s32);
s32 func_801C3CB4(void);

s32 func_801C3D34(s32 arg0) {
    s32 i;
    s32 result;

    i = 10;
    result = 2;
    func_801C3630();
    do {
        if (func_801C3DC4(arg0 * 0x10) != 0) {
            result = func_801C3CB4();
            if (result == 0) {
                break;
            }
        }
    } while (--i != 0);
    return result;
}
